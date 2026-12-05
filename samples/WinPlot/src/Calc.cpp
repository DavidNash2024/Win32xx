/////////////////////////////
// Calculator.cpp:
//

#include "pch.h"
#include <cmath>
#include "enums.h"
#include "Table.h"
#include "Node.h"
#include "Calc.h"

//////////////////////////////////////////////////////////////////////
// This code is adapted from:
//
// C++ In Action, Industrial-Strength Programming Techniques
//
//  by Bartosz Milewski
//  www.relisoft.com\book\index.htm
//////////////////////////////////////////////////////////////////////


using namespace std;

namespace Calculation
{

    ////////////////////////////////////////
    // Calculator function definitions.
    //

    // Constructor.
    Calculator::Calculator(const CString& buffer)
        : m_status(eStatus::stERROR), m_parse(buffer)
    {
    }

    // Destructor.
    Calculator::~Calculator() = default;

    // Loads the calculator buffer, and checks for correct syntax.
    // Use Get_Status() to verify the expression syntax.
    void Calculator::Input(const CString& buffer)
    {
        m_parse.Input(buffer);

        // Delete the old node tree
        m_tree.reset();

        m_status = eStatus::stOK;
        m_tree = Expression();

        // Should be at the end of the buffer, otherwise the expression is invalid.
        eToken Token = m_parse.GetToken();
        if ((Token != eToken::tEnd) || (m_status == eStatus::stERROR))
        {
            m_status = eStatus::stERROR;
            // delete the invalid tree if it exists
            m_tree.reset();
        }
    }

    // Returns the status of the previous operation.
    // Should be used AFTER Input() or Eval().
    //
    // 0 = Syntax Error in Expression
    // 1 = OK
    // 2 = Expression valid, but calculation produced overflow
    eStatus Calculator::GetStatus() const
    {
        return m_status;
    }

    // Evaluates the expression.  GetStatus() is set as follows:
    //  0 = ERROR
    //  1 = OK
    //  2 = OVERFLOW
    double Calculator::Evaluate()
    {
        double RetValue = 0;

        if (m_status != eStatus::stERROR)
        {
            RetValue = m_tree->Calculate(); //calculate the value
            if (IsOverflow(RetValue))
            {
                m_status = eStatus::stOVERFLOW;
            }
            else
                m_status = eStatus::stOK;
        }
        return RetValue;
    }

    // Builds the expression from branch nodes which are added or subtracted.
    // x-y+z is evaluated as:  (x-y) + z.
    NodePtr Calculator::Expression()
    {
        NodePtr node = Product();
        eToken Token = m_parse.GetToken();
        if (Token == eToken::tPlus || Token == eToken::tMinus)
        {
            // Create a BranchNode to hold one or more products.
            // {Product} +- {Product} +- {Product} ....
            // Products can be: Units or Powers or Products
            auto branch = std::make_unique<NodeBranch>(std::move(node));
            do
            {
                m_parse.AcceptToken();
                branch->AddLeaf(Product(), Token);
                Token = m_parse.GetToken();
            } while (Token == eToken::tPlus || Token == eToken::tMinus);
            node = std::move(branch);
        }
        return node;
    }

    // Builds the expression from branch nodes which are multiplied or divided.
    // x/y/z  is evaluated as (x / y)/z
    NodePtr Calculator::Product()
    {
        // x/y/z  is evaluated as (x / y)/z
        NodePtr node = Power();
        eToken Token = m_parse.GetToken();
        if (Token == eToken::tMultiply || Token == eToken::tDivide)
        {
            // Create a BranchNode to hold one or more powers.
            // {Power} */ {Power} */ {Power} ...
            // Powers can be:  Units or Powers
            auto branch = std::make_unique<NodeBranch>(std::move(node));
            do
            {
                m_parse.AcceptToken();
                branch->AddLeaf(Power(), Token);
                Token = m_parse.GetToken();
            } while (Token == eToken::tMultiply || Token == eToken::tDivide);

            node = std::move(branch);
        }

        return node;
    }

    // Builds the expression from branch nodes which are raised to the power of.
    NodePtr Calculator::Power()
    {
        NodePtr node = Unit();
        eToken Token = m_parse.GetToken();
        if (Token == eToken::tPower)
        {
            // Create a BranchNode to hold one or more units
            // {Unit} ^ {Unit} ^ {Unit} ...
            auto branch = std::make_unique<NodeBranch>(std::move(node));
            do
            {
                m_parse.AcceptToken();
                branch->AddLeaf(Unit(), Token);
                Token = m_parse.GetToken();
            } while (Token == eToken::tPower);

            node = std::move(branch);
        }

        return node;
    }

    // Builds the expression from nodes which are constants or variables.
    NodePtr Calculator::Unit()
    {
        NodePtr node;
        eToken Token = m_parse.GetToken();

        switch (Token)
        {
        case eToken::tNumber:    // number
            if (m_parse.AcceptToken())
                node = std::make_unique<NodeNumber>(m_parse.GetNumber());
            else
                m_status = eStatus::stERROR;
            break;
        case eToken::tMinus:     // unary Minus
            m_parse.AcceptToken();
            if (m_parse.GetToken() == eToken::tNumber)
            {
                m_parse.AcceptToken();
                node = std::make_unique<NodeNumber>(-m_parse.GetNumber());
            }
            else
                m_status = eStatus::stERROR;
            break;
        case eToken::tLeftParenth: // An expression within parenthesis
            m_parse.AcceptToken();
            node = Expression();

            // Expression began with '(' so must end with ')'
            if (m_parse.GetToken() == eToken::tRightParenth)
                m_parse.AcceptToken();
            else
                m_status = eStatus::stERROR;
            break;
        case eToken::tVariable:
        {
            m_parse.AcceptToken();
            if (!m_symbolTable.IsSymbol(m_parse.GetAlphaName()))
            {
                // Add new variable to symbol table
                m_symbolTable.SetValue(m_parse.GetAlphaName(), 0);
            }

            if (m_parse.GetToken() == eToken::tEqual)
            {
                m_parse.AcceptToken();
                auto child = Expression();
                node = std::make_unique<NodeAssign>(std::move(child), m_symbolTable, m_parse.GetAlphaName());
            }
            else
                node = std::make_unique<NodeVariable>(m_symbolTable, m_parse.GetAlphaName());
        }
        break;
        case eToken::tFunction:
            m_parse.AcceptToken();
            if (m_parse.GetToken() == eToken::tLeftParenth)
            {
                FunctionTable functionTable;
                CString functionName = m_parse.GetAlphaName();
                PFunction pFunction = functionTable.GetFunction(functionName);  // pointer to the function
                if (pFunction != nullptr)
                {
                    m_parse.AcceptToken();

                    // Create node tree for expression between parenthesis.
                    auto nodeTree = Expression();

                    if (m_status != eStatus::stERROR)
                        node = std::make_unique<NodeFunction>(functionName, std::move(nodeTree));

                    // Expression began with '(' so must end with ')'
                    if (m_parse.GetToken() == eToken::tRightParenth) m_parse.AcceptToken();
                    else m_status = eStatus::stERROR;
                }
                else m_status = eStatus::stERROR;
            }
            else
                m_status = eStatus::stERROR;
            break;
        default:
            m_status = eStatus::stERROR;
            break;
        }
        // Clean up any mess before returning the node.
        if (m_status == eStatus::stERROR)
            node.reset();

        return node;
    }

    void Calculator::SetVariable(const CString& variableName, double value)
    {
        m_symbolTable.SetValue(variableName, value);
    }

    bool Calculator::IsOverflow(double value)
    {
        // This code could give rise to compatibility issues.
        // Verify when migrating to a different version of compiler

        double inf = HUGE_VAL;       //Infinity
        double neg_inf = -HUGE_VAL;  //Negative Infinity

        // Return true when value is "Not A Number" (NaN).
        // examples of NaN are:  0/0,  sqrt(-1), infinity/infinity
        if ((value == inf) || (value == neg_inf) || (value != value))
            return true;
        else
            return false;
    }


    ///////////////////////////////////////////////
    // Parser function definitions
    //

    // Constructor.
    Calculator::Parser::Parser(const CString& buffer)
        : m_buffer(buffer), m_index(0), m_number(0)
    {
    }

    // Destructor.
    Calculator::Parser::~Parser()
    {
    }

    // Identifies the current token type.
    eToken Calculator::Parser::GetToken()
    {
        eToken Token;
        int Index = m_index;
        LPCWSTR charArray = m_buffer.c_str();

        // Move past white space
        while (isspace(charArray[Index]))
            Index++;

        // Check the next char
        switch (charArray[Index])
        {
        case '+':
            Token = eToken::tPlus;
            break;
        case '-':
            Token = eToken::tMinus;
            break;
        case '*':
            Token = eToken::tMultiply;
            break;
        case '/':
            Token = eToken::tDivide;
            break;
        case '^':
            Token = eToken::tPower;
            break;
        case '0': case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9': case '.':
            Token = eToken::tNumber;
            break;
        case '(':
            Token = eToken::tLeftParenth;
            break;
        case ')':
            Token = eToken::tRightParenth;
            break;
        case '=':
            Token = eToken::tEqual;
            break;
        case '\0':
            Token = eToken::tEnd;
            break;
        default:
            if (isalpha(charArray[Index]) || charArray[Index] == '_')
            {
                m_alphaName = "";
                int TempIndex = Index;
                do
                {
                    m_alphaName += charArray[TempIndex++];
                } while (isalnum(charArray[TempIndex]));

                // AlphaName could be either a function or a variable.
                FunctionTable functionTable;
                if (functionTable.IsFunction(m_alphaName))
                    Token = eToken::tFunction;
                else
                    Token = eToken::tVariable;
            }
            else
                Token = eToken::tUnknown;
            break;
        }

        return Token;
    }

    // Retrieves the next token from the buffer.
    bool Calculator::Parser::AcceptToken()
    {
        bool bRet = true;
        eToken Token = GetToken();

        // Move past white space
        while (isspace(m_buffer[m_index]))
            m_index++;

        switch (Token)
        {
        case eToken::tNumber:
        {
            LPWSTR p;
            LPCWSTR charArray = m_buffer.c_str();
            double value = _tcstod(charArray + m_index, &p);
            if (p != charArray)
            {
                m_index = static_cast<int>(p - charArray);
                m_number = value;
            }
            else
            {
                // A valid number could not be formed
                bRet = false;
                m_index++;
            }
            break;
        }
        case eToken::tVariable:
            m_index += m_alphaName.GetLength();
            break;
        case eToken::tFunction:
            m_index += m_alphaName.GetLength();
            break;
        default:
            m_index++;
            break;
        }

        return bRet;
    }

    // Stores the calculator input in the buffer.
    void Calculator::Parser::Input(const CString& buffer)
    {
        m_buffer = buffer;
        m_index = 0;
    }


} // namespace Calculation
