#pragma once

#include <vector>

#include "Iterator.h"
#include "PlanTypes.h"

// Merge join and the set operations: both inputs arrive sorted.
//   MergeJoinPlan (left, right, leftKeys, rightKeys, type)
//       joins on leftKeys[i] = rightKeys[i]; 'type' is one of the 8 JoinTypes
//       (inner, 3 outer, left/right semi, left/right anti); inputs sorted on
//       their keys
//   MergeJoinPlan (left, right, setType)
//       INTERSECT, UNION, DIFFERENCE on whole rows, with set semantics
//       (duplicates removed); inputs sorted on all columns
//
class MergeJoinPlan : public Plan
{
	friend class MergeJoinIterator;
public:
	MergeJoinPlan (Plan * const left, Plan * const right,
			std::vector<int> const & leftKeys, std::vector<int> const & rightKeys,
			JoinType const type = INNER);
	MergeJoinPlan (Plan * const left, Plan * const right, SetType const type);
	~MergeJoinPlan ();
	Iterator * init () const;
private:
	Plan * const _left;
	Plan * const _right;
	std::vector<int> const _leftKeys;   // empty for a set operation: all columns
	std::vector<int> const _rightKeys;
	bool const _isSetOperation;         // which constructor built this plan
	JoinType const _joinType;           // join only
	SetType const _setType;             // set operation only
}; // class MergeJoinPlan

class MergeJoinIterator : public Iterator
{
public:
	MergeJoinIterator (MergeJoinPlan const * const plan);
	~MergeJoinIterator ();
	Record * next ();
private:
	MergeJoinPlan const * const _plan;
	Iterator * const _left;
	Iterator * const _right;
}; // class MergeJoinIterator
