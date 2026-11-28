#pragma once

#include <string>

#include "Iterator.h"
#include "PlanTypes.h"

// Selection: keeps the rows whose 'column' compares with 'value' as 'op'
// says (EQ, NE, LT, LE, GT, GE, CONTAINS, IS_NULL, NOT_NULL; PlanTypes.h).
// Values compare as in the sort.  A NULL passes only IS_NULL.
//
class FilterPlan : public Plan
{
	friend class FilterIterator;
public:
	FilterPlan (Plan * const input, int const column, Op const op,
			char const * const value);
	~FilterPlan ();
	Iterator * init () const;
private:
	Plan * const _input;
	int const _column;          // 0-based column position
	Op const _op;
	std::string const _value;   // a copy: unused by IS_NULL and NOT_NULL
}; // class FilterPlan

class FilterIterator : public Iterator
{
public:
	FilterIterator (FilterPlan const * const plan);
	~FilterIterator ();
	Record * next ();
private:
	FilterPlan const * const _plan;
	Iterator * const _input;
	RowCount _consumed, _produced;
}; // class FilterIterator
