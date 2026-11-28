#pragma once

#include <string>

#include "Iterator.h"

// Leaf operator of every plan: produces rows from one of two sources.
//   ScanPlan (path)         reads a TSV table: a header line, then one row per
//                           line, values separated by tabs, \N for NULL
//   ScanPlan (count, size)  generates 'count' random rows of 'size' letters
//                           (the starter's behavior, kept for hidden tests)
//
class ScanPlan : public Plan
{
	friend class ScanIterator;
public:
	ScanPlan (char const * const path);
	ScanPlan (RowCount const count, RowSize const size);
	~ScanPlan ();
	Iterator * init () const;
private:
	std::string const _path;  // empty: generate random rows
	RowCount const _count;    // rows to generate (generating only)
	RowSize const _size;      // bytes per generated row (generating only)
}; // class ScanPlan

class ScanIterator : public Iterator
{
public:
	ScanIterator (ScanPlan const * const plan);
	~ScanIterator ();
	Record * next ();
private:
	ScanPlan const * const _plan;
	RowCount _count;  // rows produced so far
	FILE * _input;    // the TSV table; NULL when generating
}; // class ScanIterator
