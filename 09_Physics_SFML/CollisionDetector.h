#pragma once

#include <vector>
#include <mutex>

#include "../Common/ThreadPool.h"
#include "../Common/UniformGrid.h"
#include "PhysicsTypes.h"

using namespace std;
class ThreadPool;
/*
* La détection des collisions, en deux étapes :
*   - Broad phase  : une grille donne les paires de corps PROCHES (leurs boîtes se touchent) ;
*   - Narrow phase : pour chaque paire, le contact exact (normale, pénétration, masses, rebond).
*/
class CollisionDetector
{
public:
	explicit CollisionDetector(const PhysicsSettings& _settings);


	 //_firstMoving : les corps d'avant sont fixes (les picots) et ne cherchent pas de paires eux-mêmes 
	void BroadPhase(const vector<Body>& _bodies, const int _firstMoving, ThreadPool& _pool);
	//void NarrowPhase(const vector<Body>& _bodies, const float _subDeltaTime);
	void NarrowPhase(const vector<Body>& _bodies, const float _subDeltaTime, ThreadPool& _pool);

	vector<Contact>& GetContacts()
	{
		return contacts;
	}

	int GetContactCount() const
	{
		return static_cast<int>(contacts.size());
	}

private:
	const PhysicsSettings& settings;
	/*UniformGrid staticGrid; 
	UniformGrid movingGrid; */
	UniformGrid grid; 
	// vector<Pair> pairs;
	vector<Contact> contacts;
	vector<vector<Contact>> batchContacts;
	bool staticGridMade = false;
	/*vector<float> slotX, slotY, slotR;
	vector<int> slotId;*/
	// mutex pairMutex;
	vector<vector<Pair>> allPairs;
};
