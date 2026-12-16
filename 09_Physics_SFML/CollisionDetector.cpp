#include "CollisionDetector.h"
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
	//staticGrid.Configure(settings.worldWidth, settings.worldHeight, 2.0f * max(settings.maxRadius, settings.pegRadius));
	//movingGrid.Configure(settings.worldWidth, settings.worldHeight, 2.0f * max(settings.maxRadius, settings.pegRadius));
	grid.Configure(settings.worldWidth, settings.worldHeight, 2.0f * max(settings.maxRadius, settings.pegRadius));
}

#pragma region Micro opti 

/*void CollisionDetector::BroadPhase(const vector<Body>& _bodies, const int _firstMoving)
{
	const int _movingCount = static_cast<int>(_bodies.size()) - _firstMoving;

	if (!staticGridMade)
	{
		staticGrid.Build(static_cast<int>(_firstMoving), [&_bodies](const int _index) { return _bodies[_index].position; });
		staticGridMade = true;
	}

	movingGrid.Build(_movingCount, [_firstMoving, &_bodies](const int _index) {
		int bodyId = _firstMoving + _index;
		return _bodies[bodyId].position; });


	// Chaque corps mobile contre les corps des 9 cellules autour 
	pairs.clear();
	for (int _index = 0; _index < _movingCount; ++_index)
	{
		int _bodyId = _firstMoving + _index;
		const Body& _body = _bodies[_bodyId];

		{
			const int _cell = staticGrid.CellIndex(_body.position);
			const int _cellX = staticGrid.CellX(_cell);
			const int _cellY = staticGrid.CellY(_cell);

			for (int _y = max(_cellY - 1, 0); _y <= min(_cellY + 1, staticGrid.GetRowCount() - 1); ++_y)
			{
				for (int _x = max(_cellX - 1, 0); _x <= min(_cellX + 1, staticGrid.GetColumnCount() - 1); ++_x)
				{
					const int _c = staticGrid.CellAt(_x, _y);
					for (int _slot = staticGrid.CellBegin(_c); _slot < staticGrid.CellEnd(_c); ++_slot)
					{
						const int _other = staticGrid.ItemAt(_slot);   
						const Body& _o = _bodies[_other];
						const float _reach = _body.radius + _o.radius;
						if (abs(_body.position.x - _o.position.x) < _reach &&
							abs(_body.position.y - _o.position.y) < _reach)
							pairs.push_back({ _bodyId, _other });
					}
				}
			}
		}


		{
			const int _cell = movingGrid.CellOf(_index);
			const int _cellX = movingGrid.CellX(_cell);
			const int _cellY = movingGrid.CellY(_cell);

			for (int _y = max(_cellY - 1, 0); _y <= min(_cellY + 1, movingGrid.GetRowCount() - 1); ++_y)
			{
				for (int _x = max(_cellX - 1, 0); _x <= min(_cellX + 1, movingGrid.GetColumnCount() - 1); ++_x)
				{
					const int _cell = movingGrid.CellAt(_x, _y);
					for (int _slot = movingGrid.CellBegin(_cell); _slot < movingGrid.CellEnd(_cell); ++_slot)
					{
						const int _otherId = movingGrid.ItemAt(_slot);
						if (_otherId <= _index) {
							continue; // Deux corps mobiles : chaque paire une seule fois. Contre un picot : toujours
						}
						const int _other = _firstMoving + _otherId;
						const Body& _otherBody = _bodies[_other];
						const float _reach = _body.radius + _otherBody.radius;
						if (abs(_body.position.x - _otherBody.position.x) < _reach && abs(_body.position.y - _otherBody.position.y) < _reach)
						{
							pairs.push_back({ _bodyId, _other }); // Un seul vector pour toutes les paires
						}
					}
				}
			}
		}
	}
}*/

/*void CollisionDetector::BroadPhase(const vector<Body>& _bodies, const int _firstMoving)
{
	grid.Build(static_cast<int>(_bodies.size()), [&_bodies](const int _index) { return _bodies[_index].position; });

	const int _rows = grid.GetRowCount(), _cols = grid.GetColumnCount();

	// Chaque corps mobile contre les corps des 9 cellules autour 
	pairs.clear();
	for (int _index = _firstMoving; _index < static_cast<int>(_bodies.size()); ++_index)
	{
		const Body& _body = _bodies[_index];
		const int _cellX = grid.CellX(grid.CellOf(_index));
		const int _cellY = grid.CellY(grid.CellOf(_index));

		const int _y0 = max(_cellY - 1, 0), _y1 = min(_cellY + 1, _rows - 1);
		const int _x = max(_cellX - 1, 0), _x1 = min(_cellX + 1, _cols - 1);

		for (int _y = _y0; _y <= _y1; ++_y)
		{
			const int _begin = grid.CellBegin(grid.CellAt(_x, _y));
			const int _end = grid.CellEnd(grid.CellAt(_x1, _y));

			for (int _slot = _begin; _slot < _end; ++_slot) 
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
}*/

/*void CollisionDetector::BroadPhase(const vector<Body>& _bodies, const int _firstMoving)
{
	const int n = static_cast<int>(_bodies.size());
	slotX.resize(n); slotY.resize(n); slotR.resize(n); slotId.resize(n);

	grid.Build(static_cast<int>(_bodies.size()), [this, &_bodies](const int _index) {
		return _bodies[_index].position; 
	});

	for (int _slot = 0; _slot < n; _slot++)
	{
		const int _id = grid.ItemAt(_slot);
		const Body& _b = _bodies[_id];
		slotX[_slot] = _b.position.x;
		slotY[_slot] = _b.position.y;
		slotR[_slot] = _b.radius;
		slotId[_slot] = _id;
	}

	// Chaque corps mobile contre les corps des 9 cellules autour 
	pairs.clear();
	for (int _index = _firstMoving; _index < static_cast<int>(_bodies.size()); ++_index)
	{
		const float _px = _bodies[_index].position.x;
		const float _py = _bodies[_index].position.y;
		const float _pr = _bodies[_index].radius;

		// const Body& _body = _bodies[_index]; | enleve du cache inutile
		const int _cellX = grid.CellX(grid.CellOf(_index));
		const int _cellY = grid.CellY(grid.CellOf(_index));

		for (int _y = max(_cellY - 1, 0); _y <= min(_cellY + 1, grid.GetRowCount() - 1); ++_y)
		{
			for (int _x = max(_cellX - 1, 0); _x <= min(_cellX + 1, grid.GetColumnCount() - 1); ++_x)
			{
				const int _cell = grid.CellAt(_x, _y);
				for (int _slot = grid.CellBegin(_cell); _slot < grid.CellEnd(_cell); ++_slot)
				{
					if (slotId[_slot] >= _firstMoving && slotId[_slot] <= _index)
					{
						continue; // Deux corps mobiles : chaque paire une seule fois. Contre un picot : toujours
					}
					// const Body& _otherBody = _bodies[_other]; | enleve du cache inutile
					const float _reach = _pr + slotR[_slot];
					if (abs(_px - slotX[_slot]) < _reach && abs(_py - slotY[_slot]) < _reach)
					{
						pairs.push_back({ _index, slotId[_slot] }); // Un seul vector pour toutes les paires
					}
				}
			}
		}
	}
}*/

/*void CollisionDetector::BroadPhase(const vector<Body>& _bodies, const int _firstMoving, ThreadPool& _threadPool)
{
	grid.Build(static_cast<int>(_bodies.size()), [&_bodies](const int _index) { return _bodies[_index].position; });

	//Chaque corps mobile contre les corps des 9 cellules autour 
	pairs.clear();

	_threadPool.ParallelFor(_bodies.size(), 200, [&](int _batch, int _begin, int _end) {

		for (int _index = _begin; _index < _end; ++_index)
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
						if (fabsf(_body.position.x - _otherBody.position.x) < _reach && fabsf(_body.position.y - _otherBody.position.y) < _reach)
						{
							lock_guard<mutex> _guard(pairMutex);
							pairs.push_back({ _index, _other }); // Un seul vector pour toutes les paires
						}
					}
				}
			}
		}
	});
}*/
#pragma endregion


/*void CollisionDetector::BroadPhase(const vector<Body>& _bodies, const int _firstMoving)
{
	grid.Build(static_cast<int>(_bodies.size()), [&_bodies](const int _index) { return _bodies[_index].position; });

	//Chaque corps mobile contre les corps des 9 cellules autour 
	//pairs.clear();
	
	const int _count = static_cast<int>(_bodies.size()) - _firstMoving;
	const int _chunkSize = 40; // a voir mais pour le momnt meilleur val                                  
	const int _totalChunks = (_count + _chunkSize - 1) / _chunkSize;  

	allPairs.resize(_totalChunks);
	for (auto& _v : allPairs) _v.clear();

	for (int _chunkId = 0; _chunkId < _totalChunks; _chunkId++) // mono 
	{
		const int _begin = _firstMoving + _chunkId * _chunkSize;
		const int _end = min(_begin + _chunkSize, static_cast<int>(_bodies.size()));

		for (int _index = _begin; _index < _end; ++_index)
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
						if (fabsf(_body.position.x - _otherBody.position.x) < _reach && fabsf(_body.position.y - _otherBody.position.y) < _reach)
						{
							allPairs[_chunkId].push_back({_index, _other}); // Un seul vector pour toutes les paires
						}
					}
				}
			}
		}
	}
}*/

void CollisionDetector::BroadPhase(const vector<Body>& _bodies, const int _firstMoving, ThreadPool& _pool)
{
	grid.Build(static_cast<int>(_bodies.size()), [&_bodies](const int _index) { return _bodies[_index].position; });

	//Chaque corps mobile contre les corps des 9 cellules autour 
	//pairs.clear();

	const int _count = static_cast<int>(_bodies.size()) - _firstMoving;
	const int _chunkSize = 135; // a voir mais pour le momnt meilleur val                                  
	const int _totalChunks = (_count + _chunkSize - 1) / _chunkSize;

	allPairs.resize(_totalChunks);
	for (auto& _v : allPairs) _v.clear();

	_pool.ParallelFor(_count, _chunkSize, [&](int _batchId, int _begin, int _end) {
		{
			for (int _index = _begin; _index < _end; ++_index)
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
							if (fabsf(_body.position.x - _otherBody.position.x) < _reach && fabsf(_body.position.y - _otherBody.position.y) < _reach)
							{
								allPairs[_batchId].push_back({ _index, _other }); // Un seul vector pour toutes les paires
							}
						}
					}
				}
			}
		}
	});
}

/*void CollisionDetector::NarrowPhase(const vector<Body>& _bodies, const float _subDeltaTime)
{
	// a tester avec un vector de vector ou petit lots a voir ce qu'est le petit lot
	contacts.clear();
	for (const vector<Pair>& _pairVec : allPairs)
	{
		for (const Pair& _pair : _pairVec)
		{
			const Body& _a = _bodies[_pair.a];
			const Body& _b = _bodies[_pair.b];
			const sf::Vector2f _delta = _b.position - _a.position;
			const float _distanceSquared = Dot(_delta, _delta);
			const float _reach = _a.radius + _b.radius;
			if (_distanceSquared >= _reach * _reach || _distanceSquared < 1e-8f)
			{
				continue; // Boîtes qui se touchent, cercles qui ne se touchent pas
			}

			const shared_ptr<const Material> _materialA = _a.material; // On garde les matériaux vivants pendant le calcul
			const shared_ptr<const Material> _materialB = _b.material;
			const float _restitution = max(_materialA->restitution, _materialB->restitution);

			const float _distance = sqrt(_distanceSquared);
			Contact _contact;
			_contact.a = _pair.a;
			_contact.b = _pair.b;
			_contact.normal = _delta / _distance;
			_contact.normalMass = 1.0f / (_a.inverseMass + _b.inverseMass);

			// Vitesse de séparation visée : rebond si le choc est franc, sinon on corrige doucement la pénétration 
			const float _approachSpeed = -Dot(_b.velocity - _a.velocity, _contact.normal);
			const float _bounce = _approachSpeed > 30.0f ? _restitution * _approachSpeed : 0.0f;
			const float _penetration = _reach - _distance;
			const float _push = settings.positionCorrection * max(0.0f, _penetration - 0.2f) / _subDeltaTime;
			_contact.bias = max(_bounce, _push);
			contacts.push_back(_contact);
		}
	}
}*/

void CollisionDetector::NarrowPhase(const vector<Body>& _bodies, const float _subDeltaTime, ThreadPool& _pool)
{
	// a tester avec un vector de vector ou petit lots a voir ce qu'est le petit lot
	contacts.clear();

	_pool.ParallelFor(allPairs.size(), 1, [&](int _batchId, int _begin, int _end) {
		{
			vector<Pair> _currentVec = allPairs[_batchId]; // pour eviter le mutex est il possible de trouver une maniere d'ordonner pour ne pas ecrire ou lire les meme valeur ( je pense pas )

			pairMutex.lock(); // mutex 5 fois moins che qu'un lock guard mais quand meme 2 fois plus cher min que sans protection
			for (Pair& _pair : _currentVec) {
				const Body& _a = _bodies[_pair.a];
				const Body& _b = _bodies[_pair.b];
				const sf::Vector2f _delta = _b.position - _a.position;
				const float _distanceSquared = Dot(_delta, _delta);
				const float _reach = _a.radius + _b.radius;
				if (_distanceSquared >= _reach * _reach || _distanceSquared < 1e-8f)
				{
					continue; // Boîtes qui se touchent, cercles qui ne se touchent pas
				}

				const shared_ptr<const Material> _materialA = _a.material; // On garde les matériaux vivants pendant le calcul
				const shared_ptr<const Material> _materialB = _b.material;
				const float _restitution = max(_materialA->restitution, _materialB->restitution);

				const float _distance = sqrt(_distanceSquared);
				Contact _contact;
				_contact.a = _pair.a;
				_contact.b = _pair.b;
				_contact.normal = _delta / _distance;
				_contact.normalMass = 1.0f / (_a.inverseMass + _b.inverseMass);

				// Vitesse de séparation visée : rebond si le choc est franc, sinon on corrige doucement la pénétration 
				const float _approachSpeed = -Dot(_b.velocity - _a.velocity, _contact.normal);
				const float _bounce = _approachSpeed > 30.0f ? _restitution * _approachSpeed : 0.0f;
				const float _penetration = _reach - _distance;
				const float _push = settings.positionCorrection * max(0.0f, _penetration - 0.2f) / _subDeltaTime;
				_contact.bias = max(_bounce, _push);
				contacts.push_back(_contact);
			}
			pairMutex.unlock();
		}

	});
}
