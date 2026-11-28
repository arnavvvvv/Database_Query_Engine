#include "Witness.h"

WitnessPlan::WitnessPlan (Plan * const input) : _input (input)
{
	TRACE (false);
	ParamAssert (input != NULL);
} // WitnessPlan::WitnessPlan

WitnessPlan::~WitnessPlan ()
{
	TRACE (false);
	delete _input;
} // WitnessPlan::~WitnessPlan

Iterator * WitnessPlan::init () const
{
	TRACE (false);
	return new WitnessIterator (this);
} // WitnessPlan::init

WitnessIterator::WitnessIterator (WitnessPlan const * const plan) :
	_plan (plan), _input (plan->_input->init ()), _count (0)
{
	TRACE (false);
} // WitnessIterator::WitnessIterator

WitnessIterator::~WitnessIterator ()
{
	TRACE (false);
	delete _input;
	traceprintf ("passed %lu rows\n", (unsigned long) (_count));
} // WitnessIterator::~WitnessIterator

Record * WitnessIterator::next ()
{
	TRACE (false);

	// TODO (step 8): record input properties / check the operator's output
	Record * const row = _input->next ();
	if (row != NULL)  ++ _count;
	return row;
} // WitnessIterator::next
