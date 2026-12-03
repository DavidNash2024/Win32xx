/////////////////////////////
// Node.cpp
//


#include "pch.h"
#include <cmath>
#include "enums.h"
#include "Table.h"
#include "Node.h"

namespace Calc
{

    ////////////////////////////////////
    // Node_Number function definitions.
    //
    Node_Number::Node_Number(double number) : m_number(number)
    {
    }

    double Node_Number::Calc() const
    {
        return m_number;
    }

    ////////////////////////////////////
    // Node_Branch function definitions.
    //
    double Node_Branch::Calc() const
    {
        double Value = 0.0;
        for (unsigned u = 0; u < m_leaves.size(); ++u)
        {
            double nodeVal = m_leaves[u]->Calc();
            switch (m_tokens[u])
            {
            case eToken::tPlus:
                Value += nodeVal;
                break;
            case eToken::tMinus:
                Value -= nodeVal;
                break;
            case eToken::tMultiply:
                Value *= nodeVal;
                break;
            case eToken::tDivide:
                Value /= nodeVal;
                break;
            case eToken::tPower:
                Value = pow(Value, nodeVal);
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
    Node_Variable::Node_Variable(SymbolTable& symTab, const CString& symbol)
        : m_symTab(symTab), m_symbol(symbol)
    {
    }

    double Node_Variable::Calc() const
    {
        return m_symTab.GetValue(m_symbol);
    }

    ////////////////////////////////////
    // Node_Assign function definitions.
    //
    Node_Assign::Node_Assign(NodePtr node, SymbolTable& symTab, const CString& symbol)
        : m_node(std::move(node)), m_symTab(symTab), m_symbol(symbol)
    {
    }

    double Node_Assign::Calc() const
    {
        double var = m_node->Calc();
        m_symTab.SetValue(m_symbol, var);
        return var;
    }

    //////////////////////////////////////
    // Node_Function function definitions.
    //
    Node_Function::Node_Function(CString funName, NodePtr node)
        : m_funcName(funName), m_pNode(std::move(node))
    {
    }

    double Node_Function::Calc() const
    {
        FunctionTable funTab;
        PFun pFun = funTab.GetFun(m_funcName);

        // Call the function pointed to by pFun on the evaluated expression.
        return (*pFun)(m_pNode->Calc());
    }

} // namespace Calc
