#include "ContactSolver.h"

#include <algorithm>
#include <cmath>

namespace
{
	float Dot(const sf::Vector2f _a, const sf::Vector2f _b)
	{
		return _a.x * _b.x + _a.y * _b.y;
	}
}

void ContactSolver::Solve(vector<Contact>& _contacts, vector<Body>& _bodies, const int _iterations, ThreadPool& _pool) const
{
			for (int _iteration = 0; _iteration < _iterations; ++_iteration)
			{
				_pool.ParallelFor(static_cast<int>(_contacts.size()),1000,[this, &_contacts, &_bodies](int _batchIndex, int _begin, int _end)
					{
						for (int i = _begin; i < _end; ++i)
						{
							SolveContact(_contacts[i], _bodies);
						}
					});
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
