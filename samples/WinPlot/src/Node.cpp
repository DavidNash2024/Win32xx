/////////////////////////////
// Node.cpp
//


#include "pch.h"
#include <cmath>
#include "enums.h"
#include "Table.h"
#include "Node.h"

namespace Calculation
{

    ////////////////////////////////////
    // Node_Number function definitions.
    //
    NodeNumber::NodeNumber(double number) : m_number(number)
    {
    }

    double NodeNumber::Calculate() const
    {
        return m_number;
    }

    ////////////////////////////////////
    // Node_Branch function definitions.
    //
    double NodeBranch::Calculate() const
    {
        double Value = 0.0;
        for (unsigned u = 0; u < m_leaves.size(); ++u)
        {
            double nodeValue = m_leaves[u]->Calculate();
            switch (m_tokens[u])
            {
            case eToken::tPlus:
                Value += nodeValue;
                break;
            case eToken::tMinus:
                Value -= nodeValue;
                break;
            case eToken::tMultiply:
                Value *= nodeValue;
                break;
            case eToken::tDivide:
                Value /= nodeValue;
                break;
            case eToken::tPower:
                Value = pow(Value, nodeValue);
                break;
            default:
                break;
            }
        }
        return Value;
    }

    //////////////////////////////////////
    // Node_Variable function definitions.
    //
    NodeVariable::NodeVariable(SymbolTable& symbolTable, const CString& symbol)
        : m_symbolTable(symbolTable), m_symbol(symbol)
    {
    }

    double NodeVariable::Calculate() const
    {
        return m_symbolTable.GetValue(m_symbol);
    }

    ////////////////////////////////////
    // Node_Assign function definitions.
    //
    NodeAssign::NodeAssign(NodePtr node, SymbolTable& symbolTable, const CString& symbol)
        : m_node(std::move(node)), m_symbolTable(symbolTable), m_symbol(symbol)
    {
    }

    double NodeAssign::Calculate() const
    {
        double value = m_node->Calculate();
        m_symbolTable.SetValue(m_symbol, value);
        return value;
    }

    //////////////////////////////////////
    // Node_Function function definitions.
    //
    NodeFunction::NodeFunction(CString functionName, NodePtr node)
        : m_functionName(functionName), m_pNode(std::move(node))
    {
    }

    double NodeFunction::Calculate() const
    {
        FunctionTable functionTable;
        PFunction pFunction = functionTable.GetFunction(m_functionName);

        // Call the function pointed to by pFun on the evaluated expression.
        return (*pFunction)(m_pNode->Calculate());
    }

} // namespace Calc
