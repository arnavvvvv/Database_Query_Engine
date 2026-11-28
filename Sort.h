#pragma once

#include <vector>

#include "Iterator.h"
#include "PlanTypes.h"

// Sort operator, the "property enforcer" that produces sorted streams for
// InStream and MergeJoin.  Besides sorting (mode PLAIN) it also does in-sort
// duplicate removal (DISTINCT) and in-sort grouping (COUNT): see PlanTypes.h.
//   keys     the sort key: 0-based column positions, most significant first
//   mode     PLAIN, DISTINCT, COUNT, COUNT_DISTINCT
//   counted  COUNT only: the column whose non-NULL values are counted,
//            or ALL_ROWS for count (*)
//
class SortPlan : public Plan
{
	friend class SortIterator;
public:
	SortPlan (Plan * const input, std::vector<int> const & keys,
			SortMode const mode = PLAIN, int const counted = ALL_ROWS);
	~SortPlan ();
	Iterator * init () const;
private:
	Plan * const _input;
	std::vector<int> const _keys;
	SortMode const _mode;
	int const _counted;
}; // class SortPlan

class SortIterator : public Iterator
{
public:
	SortIterator (SortPlan const * const plan);
	~SortIterator ();
	Record * next ();
private:
	SortPlan const * const _plan;
	Iterator * const _input;
	RowCount _consumed, _produced;
	std::vector<Record *> _rows;  // all input rows, sorted in the constructor
}; // class SortIterator
