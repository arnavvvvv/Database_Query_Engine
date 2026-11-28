#include "Filter.h"

FilterPlan::FilterPlan (Plan * const input, int const column, Op const op,
		char const * const value)
	: _input (input), _column (column), _op (op),
	_value (value != NULL ? value : "")
{
	TRACE (false);
	ParamAssert (input != NULL);
	ParamAssert (column >= 0);
} // FilterPlan::FilterPlan

FilterPlan::~FilterPlan ()
{
	TRACE (false);
	delete _input;
} // FilterPlan::~FilterPlan

Iterator * FilterPlan::init () const
{
	TRACE (false);
	return new FilterIterator (this);
} // FilterPlan::init

FilterIterator::FilterIterator (FilterPlan const * const plan) :
	_plan (plan), _input (plan->_input->init ()),
	_consumed (0), _produced (0)
{
	TRACE (false);
} // FilterIterator::FilterIterator

FilterIterator::~FilterIterator ()
{
	TRACE (false);

	delete _input;

	traceprintf ("produced %lu of %lu rows\n",
			(unsigned long) (_produced),
			(unsigned long) (_consumed));
} // FilterIterator::~FilterIterator

Record * FilterIterator::next ()
{
	TRACE (false);

	// TODO (step 3): evaluate the predicate; rows that fail it are deleted
	// here, since a filter is their final consumer
	Record * const row = _input->next ();
	if (row == NULL)  return NULL;

	++ _consumed;
	++ _produced;
	return row;
} // FilterIterator::next
