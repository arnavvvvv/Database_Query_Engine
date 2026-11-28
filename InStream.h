#pragma once

#include <vector>

#include "Iterator.h"
#include "PlanTypes.h"

// In-stream duplicate removal and grouping: the same modes as SortPlan,
// but on an input that is ALREADY sorted on 'keys', so each output row
// needs only a comparison with the previous input row (no memory beyond
// one group).
//   keys     the grouping key: 0-based column positions
//   mode     DISTINCT, COUNT, COUNT_DISTINCT (never PLAIN)
//   counted  COUNT only: the counted column, or ALL_ROWS for count (*)
//
class InStreamPlan : public Plan
{
	friend class InStreamIterator;
public:
	InStreamPlan (Plan * const input, std::vector<int> const & keys,
			SortMode const mode, int const counted = ALL_ROWS);
	~InStreamPlan ();
	Iterator * init () const;
private:
	Plan * const _input;
	std::vector<int> const _keys;
	SortMode const _mode;
	int const _counted;
}; // class InStreamPlan

class InStreamIterator : public Iterator
{
public:
	InStreamIterator (InStreamPlan const * const plan);
	~InStreamIterator ();
	Record * next ();
private:
	InStreamPlan const * const _plan;
	Iterator * const _input;
}; // class InStreamIterator
