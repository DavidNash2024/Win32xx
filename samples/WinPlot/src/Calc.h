/////////////////////////////
// Calculator.h:
//

//////////////////////////////////////////////////////////////////////
// This code is adapted from:
//
// C++ In Action, Industrial-Strength Programming Techniques
//
//  by Bartosz Milewski
//  www.relisoft.com\book\index.htm
//////////////////////////////////////////////////////////////////////

#pragma once

#include "enums.h"
#include "Table.h"
#include "Node.h"

// An Expression:
//   - is any valid self-contained function
//   - can contain zero or more products
//   - can contain zero or more powers
//   - can contain one or more units (separated by operators)
//   - can contain any operator
//
// A product:
//   - can contain zero or more products
//   - can contain zero or more powers
//   - can contain one or more units (separated by operators)
//   - can contain any operator except "+" or "-"  operators
//
// A Power:
//   - can contain zero or more powers
//   - can contain one or more units (separated by operators)
//   - can contain only operator "^"
//
// A unit:
//   - is a self contained number or value
//   - can be a number   e.g. -3.14
//   - can be a variable e.g. x
//   - can be a function e.g. cos(x)
//   - can be an expression enclosed within parenthesis

namespace Calculation
{

    //////////////////////////////////////////////////////////////////////
    // Calculator evaluates the expression supplied by the Input function.
    class Calculator
    {
    public:
        Calculator(const CString& buffer = "0");
        ~Calculator();

        void    Input(const CString& buffer);
        double  Evaluate();
        eStatus GetStatus() const;
        void    SetVariable(const CString& variableName, double value);

    private:

        /////////////////////////////////////////////////////////////////////
        // Parser is a nested class used by the Calculator.
        // It loads m_buffer with the expression, and identifies the parts of
        // the expression as tokens.
        class Parser
        {
        public:
            Parser(const CString& buffer = "0");
            virtual ~Parser();

            eToken  GetToken();
            bool    AcceptToken();
            void    Input(const CString& buffer);
            const   CString& GetAlphaName() const { return m_alphaName; };
            double  GetNumber() const { return m_number; };

        private:
            CString  m_buffer;
            int      m_index;
            double   m_number;
            CString  m_alphaName;
        };

        NodePtr Expression();
        NodePtr Product();
        NodePtr Power();
        NodePtr Unit();
        bool    IsOverflow(double value);

        NodePtr     m_tree;
        eStatus     m_status;
        SymbolTable m_symbolTable;
        Parser      m_parse;
    };

} // namespace Calculation

