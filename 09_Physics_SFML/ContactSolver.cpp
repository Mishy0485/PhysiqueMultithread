#include "ContactSolver.h"

#include <algorithm>
#include <bit>
#include <cmath>

namespace
{
	float Dot(const sf::Vector2f _a, const sf::Vector2f _b)
	{
		return _a.x * _b.x + _a.y * _b.y;
	}
}


void ContactSolver::ColorContacts(const vector<Contact>& _contacts, const vector<Body>& _bodies)
{
	
	if (colorGroups.size() != maxColors + 1)
	{
		colorGroups.resize(maxColors + 1);
	}
	for (vector<int>& _group : colorGroups)
	{
		_group.clear();
	}
	bodyColorMask.resize(_bodies.size());
	fill(bodyColorMask.begin(), bodyColorMask.end(), 0);

	for (int i = 0; i < static_cast<int>(_contacts.size()); ++i)
	{
		const Contact& _contact = _contacts[i];

		
		const uint64_t _used = bodyColorMask[_contact.a] | bodyColorMask[_contact.b];

		
		int _color = 0;
		while (_color < maxColors && (_used & (1ull << _color)))
		{
			++_color;
		}

		colorGroups[_color].push_back(i);

		if (_color < maxColors)
		{
			const uint64_t _bit = 1ull << _color;
			bodyColorMask[_contact.a] |= _bit;
			bodyColorMask[_contact.b] |= _bit;
		}
	}
}

void ContactSolver::Solve(vector<Contact>& _contacts, vector<Body>& _bodies, const int _iterations, ThreadPool& _pool)
{
	constexpr int _batchSize = 1000;

	ColorContacts(_contacts, _bodies);

	for (int _iteration = 0; _iteration < _iterations; ++_iteration)
	{
		for (int _color = 0; _color < maxColors; ++_color)
		{
			const vector<int>& _group = colorGroups[_color];
			if (_group.empty()) continue;

			if (_group.size() <= static_cast<size_t>(_batchSize))
			{
				for (const int _index : _group)
				{
					SolveContact(_contacts[_index], _bodies);
				}
			}
			else
			{
				_pool.ParallelFor(static_cast<int>(_group.size()), _batchSize,
					[this, &_group, &_contacts, &_bodies](int, int _begin, int _end)
					{
						for (int i = _begin; i < _end; ++i)
						{
							SolveContact(_contacts[_group[i]], _bodies);
						}
					});
			}
		}

		
		for (const int _index : colorGroups[maxColors])
		{
			SolveContact(_contacts[_index], _bodies);
		}
	}
}
void ContactSolver::SolveContact(Contact& _contact, vector<Body>& _bodies) const
{

	Body& _a = _bodies[_contact.a];
	Body& _b = _bodies[_contact.b];


	/* Impulsion normale : cumulée et jamais négative (un contact pousse, il ne tire pas) */
	const float _normalSpeed = Dot(_b.velocity - _a.velocity, _contact.normal);
	const float _oldNormal = _contact.normalImpulse;

	_contact.normalImpulse = max(0.0f, _oldNormal + _contact.normalMass * (_contact.bias - _normalSpeed));
	const sf::Vector2f _normalImpulse = _contact.normal * (_contact.normalImpulse - _oldNormal);

	_a.velocity -= _normalImpulse * _a.inverseMass; // On écrit dans a ET dans b
	_b.velocity += _normalImpulse * _b.inverseMass;


	const sf::Vector2f _tangent(-_contact.normal.y, _contact.normal.x);
	const float _tangentSpeed = Dot(_b.velocity - _a.velocity, _tangent);

	const float _maxFriction = _contact.friction * _contact.normalImpulse;

	const float _oldTangent = _contact.tangentImpulse;

	_contact.tangentImpulse = clamp(_oldTangent - _contact.normalMass * _tangentSpeed, -_maxFriction, _maxFriction);

	const sf::Vector2f _tangentImpulse = _tangent * (_contact.tangentImpulse - _oldTangent);
	_a.velocity -= _tangentImpulse * _a.inverseMass;
	_b.velocity += _tangentImpulse * _b.inverseMass;
	
}
