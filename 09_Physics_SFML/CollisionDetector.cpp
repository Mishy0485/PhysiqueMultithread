#include "CollisionDetector.h"
#include "../Common/ThreadPool.h"

#include <algorithm>
#include <cmath>

namespace
{
	float Dot(const sf::Vector2f _a, const sf::Vector2f _b)
	{
		return _a.x * _b.x + _a.y * _b.y;
	}
}

CollisionDetector::CollisionDetector(const PhysicsSettings& _settings)
	: settings(_settings)
{
	grid.Configure(settings.worldWidth, settings.worldHeight, 2.0f * max(settings.maxRadius, settings.pegRadius));
}

void CollisionDetector::BroadPhase(const vector<Body>& _bodies, const int _firstMoving)
{
	grid.Build(static_cast<int>(_bodies.size()), [&_bodies](const int _index) { return _bodies[_index].position; });

	/* Chaque corps mobile contre les corps des 9 cellules autour */
	pairs.clear();
	for (int _index = _firstMoving; _index < static_cast<int>(_bodies.size()); ++_index)
	{
		const Body& _body = _bodies[_index];
		const int _cellX = grid.CellX(grid.CellOf(_index));
		const int _cellY = grid.CellY(grid.CellOf(_index));

		for (int _y = max(_cellY - 1, 0); _y <= min(_cellY + 1, grid.GetRowCount() - 1); ++_y)
		{
			for (int _x = max(_cellX - 1, 0); _x <= min(_cellX + 1, grid.GetColumnCount() - 1); ++_x)
			{
				const int _cell = grid.CellAt(_x, _y);
				for (int _slot = grid.CellBegin(_cell); _slot < grid.CellEnd(_cell); ++_slot)
				{
					const int _other = grid.ItemAt(_slot);
					if (_other >= _firstMoving && _other <= _index)
					{
						continue; // Deux corps mobiles : chaque paire une seule fois. Contre un picot : toujours
					}
					const Body& _otherBody = _bodies[_other];
					const float _reach = _body.radius + _otherBody.radius;
					if (abs(_body.position.x - _otherBody.position.x) < _reach && abs(_body.position.y - _otherBody.position.y) < _reach)
					{
						pairs.push_back({ _index, _other }); // Un seul vector pour toutes les paires
					}
				}
			}
		}
	}
}

void CollisionDetector::NarrowPhase(const vector<Body>& _bodies, const float _subDeltaTime , ThreadPool& _threadPool)
{
	constexpr int _batchSize = 1000;
	const float _pushFactor = settings.positionCorrection / _subDeltaTime;
	const int _pairCount = static_cast<int>(pairs.size());
	const int _batchCount = (_pairCount + _batchSize - 1) / _batchSize;

	batchContacts.resize(_batchCount);
	for (vector<Contact>& _batch : batchContacts)
	{
		_batch.clear();
	}

	_threadPool.ParallelFor(_pairCount, _batchSize, [&](const int _batchIndex, const int _begin, const int _end)
		{
			vector<Contact>& _out = batchContacts[_batchIndex]; // le vecteur de CE lot

			for (int _i = _begin; _i < _end; ++_i)               // ← que la tranche du lot
			{
				const Pair& _pair = pairs[_i];                   // ← ajouté
				const Body& _a = _bodies[_pair.a];
				const Body& _b = _bodies[_pair.b];

				const sf::Vector2f _delta = _b.position - _a.position;
				const float _distanceSquared = Dot(_delta, _delta);
				const float _reach = _a.radius + _b.radius;
				if (_distanceSquared >= _reach * _reach || _distanceSquared < 1e-8f)
				{
					continue;
				}

				const Material& _materialA = *_a.material;
				const Material& _materialB = *_b.material;
				const float _restitution = max(_materialA.restitution, _materialB.restitution);

				const float _distance = sqrt(_distanceSquared);
				Contact _contact;
				_contact.a = _pair.a;
				_contact.b = _pair.b;
				_contact.normal = _delta / _distance;
				_contact.normalMass = 1.0f / (_a.inverseMass + _b.inverseMass);
				_contact.friction = sqrt(_materialA.friction * _materialB.friction);

				const float _approachSpeed = -Dot(_b.velocity - _a.velocity, _contact.normal);
				const float _bounce = _approachSpeed > 30.0f ? _restitution * _approachSpeed : 0.0f;
				const float _penetration = _reach - _distance;
				const float _push = _pushFactor * max(0.0f, _penetration - 0.2f);
				_contact.bias = max(_bounce, _push);
				_out.push_back(_contact);                        // ← dans le vecteur du lot
			}
		});

	contacts.clear();
	for (const vector<Contact>& _batch : batchContacts)          // dans l'ordre des lots
	{
		contacts.insert(contacts.end(), _batch.begin(), _batch.end());
	}
}
