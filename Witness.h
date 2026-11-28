#pragma once

#include "Iterator.h"

// Self-checking pass-through operator.  Every operator in a test plan has a
// WitnessPlan directly on each input and one directly on its output.  A
// witness hands every row on unchanged and fails when the operator it
// watches is wrong (e.g. a sort that loses rows or does not sort).
//
class WitnessPlan : public Plan
{
	friend class WitnessIterator;
public:
	WitnessPlan (Plan * const input);
	~WitnessPlan ();
	Iterator * init () const;
	Plan * input () const { return _input; }  // the plan this witness watches
private:
	Plan * const _input;
}; // class WitnessPlan

class WitnessIterator : public Iterator
{
public:
	WitnessIterator (WitnessPlan const * const plan);
	~WitnessIterator ();
	Record * next ();
private:
	WitnessPlan const * const _plan;
	Iterator * const _input;
	RowCount _count;  // rows passed through
}; // class WitnessIterator
