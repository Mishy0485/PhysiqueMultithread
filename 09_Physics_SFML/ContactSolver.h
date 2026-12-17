#pragma once

#include <vector>
#include <cstdint>

#include "../Common/ThreadPool.h"
#include "PhysicsTypes.h"

using namespace std;

class ContactSolver
{
public:
	void Solve(vector<Contact>& _contacts, vector<Body>& _bodies, const int _iterations, ThreadPool& _pool);

private:
	static constexpr int maxColors = 64;

	void SolveContact(Contact& _contact, vector<Body>& _bodies) const;
	void ColorContacts(const vector<Contact>& _contacts, const vector<Body>& _bodies);

	vector<vector<int>> colorGroups;
	vector<uint64_t> bodyColorMask;
};