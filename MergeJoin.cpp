#include "MergeJoin.h"

MergeJoinPlan::MergeJoinPlan (Plan * const left, Plan * const right,
		std::vector<int> const & leftKeys, std::vector<int> const & rightKeys,
		JoinType const type)
	: _left (left), _right (right),
	_leftKeys (leftKeys), _rightKeys (rightKeys),
	_isSetOperation (false), _joinType (type), _setType (INTERSECT)
{
	TRACE (false);
	ParamAssert (left != NULL  &&  right != NULL);
	ParamAssert ( ! leftKeys.empty ()  &&  leftKeys.size () == rightKeys.size ());
} // MergeJoinPlan::MergeJoinPlan

MergeJoinPlan::MergeJoinPlan (Plan * const left, Plan * const right,
		SetType const type)
	: _left (left), _right (right),
	_leftKeys (), _rightKeys (),
	_isSetOperation (true), _joinType (INNER), _setType (type)
{
	TRACE (false);
	ParamAssert (left != NULL  &&  right != NULL);
} // MergeJoinPlan::MergeJoinPlan

MergeJoinPlan::~MergeJoinPlan ()
{
	TRACE (false);
	delete _left;
	delete _right;
} // MergeJoinPlan::~MergeJoinPlan

Iterator * MergeJoinPlan::init () const
{
	TRACE (false);
	return new MergeJoinIterator (this);
} // MergeJoinPlan::init

MergeJoinIterator::MergeJoinIterator (MergeJoinPlan const * const plan) :
	_plan (plan),
	_left (plan->_left->init ()), _right (plan->_right->init ())
{
	TRACE (false);
} // MergeJoinIterator::MergeJoinIterator

MergeJoinIterator::~MergeJoinIterator ()
{
	TRACE (false);
	delete _left;
	delete _right;
} // MergeJoinIterator::~MergeJoinIterator

Record * MergeJoinIterator::next ()
{
	TRACE (false);
	// TODO (step 6): joins and set operations
	return NULL;
} // MergeJoinIterator::next
