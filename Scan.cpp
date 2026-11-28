#include "Scan.h"

ScanPlan::ScanPlan (char const * const path)
	: _path (path), _count (0), _size (0)
{
	TRACE (false);
	ParamAssert (path != NULL  &&  * path != '\0');
} // ScanPlan::ScanPlan

ScanPlan::ScanPlan (RowCount const count, RowSize const size)
	: _path (), _count (count), _size (size)
{
	TRACE (false);
} // ScanPlan::ScanPlan

ScanPlan::~ScanPlan ()
{
	TRACE (false);
} // ScanPlan::~ScanPlan

Iterator * ScanPlan::init () const
{
	TRACE (false);
	return new ScanIterator (this);
} // ScanPlan::init

ScanIterator::ScanIterator (ScanPlan const * const plan) :
	_plan (plan), _count (0), _input (NULL)
{
	TRACE (false);
	if ( ! _plan->_path.empty ())
	{
		_input = fopen (_plan->_path.c_str (), "r");
		FinalAssert (_input != NULL);  // a wrong path fails right here
	}
} // ScanIterator::ScanIterator

ScanIterator::~ScanIterator ()
{
	TRACE (false);
	if (_input != NULL)  fclose (_input);
	traceprintf ("produced %lu rows\n", (unsigned long) (_count));
} // ScanIterator::~ScanIterator

Record * ScanIterator::next ()
{
	TRACE (false);

	if (_input != NULL)
	{
		// TODO (step 3): parse the next TSV line into a multi-column Record
		return NULL;
	}

	// generating random rows
	if (_count >= _plan->_count)
		return NULL;

	Record * const row = new Record (_plan->_size);
	row->fillRandom ();
	++ _count;
	return row;
} // ScanIterator::next
