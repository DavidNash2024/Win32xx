/////////////////////////////
// Node.h:
//

#pragma once

namespace Calculation
{

    ///////////////////////////////////////////////////////////////////////
    // Node is the parent class of all nodes
    // The member function Calculate is a pure virtual function. This makes
    // Node an abstract class, so no instances of can be made of this class.
    // Classes inherited from this must implement the Calc function.
    class Node
    {
    public:
        Node() {}
        virtual double Calculate() const = 0;
        virtual ~Node() {}
    private:
        Node& operator=(const Node&) = delete;
    };

    using NodePtr = std::unique_ptr<Node>;

    /////////////////////////////////////////////////////////////////////////
    // A node type that holds a simple number, but not a variable or constant
    // from the SymbolTable.
    class NodeNumber : public Node
    {
    public:
        NodeNumber(double Number);
        virtual double Calculate() const;
        virtual ~NodeNumber() {}

    private:
        const double m_number;
    };


    ///////////////////////////////////////////////////////////////////////////
    // A branch node has one or more leaf nodes. All leaves will have the same
    // precedence, so a branch will combine add with subtract, or multiply with
    // divide, but not add with multiply.
    // Each leaf will in turn be either a branch node, a number node, a
    // variable node or a function node.
    class NodeBranch : public Node
    {
    public:
        explicit NodeBranch(NodePtr node)
        {
            // Branch is constructed with its first leaf.
            m_leaves.push_back(std::move(node));
            m_tokens.push_back(eToken::tPlus);
        }
        void AddLeaf(NodePtr node, eToken Token)
        {
            m_leaves.push_back(std::move(node));
            m_tokens.push_back(Token);
        }
        virtual double Calculate() const;

    private:
        std::vector<NodePtr> m_leaves;
        std::vector<eToken>  m_tokens;
    };


    //////////////////////////////////////////
    // Retrieves values from the symbol table.
    class NodeVariable : public Node
    {
    public:
        NodeVariable(SymbolTable& symbolTable, const CString& symbol);
        virtual ~NodeVariable() {}
        virtual double Calculate() const;

    private:
        const SymbolTable& m_symbolTable;
        CString m_symbol;
    };


    ////////////////////////////////////////////////////
    // Assigns the value of an expression to a variable.
    class NodeAssign : public Node
    {
    public:
        NodeAssign(NodePtr node, SymbolTable& symbolTable, const CString& symbol);
        virtual double Calculate() const;

    private:
        NodePtr m_node;
        SymbolTable& m_symbolTable;
        CString m_symbol;
    };


    //////////////////////////////////////////////////////////////
    // Calls a math function on the expression pointed to by node.
    class NodeFunction : public Node
    {
    public:
        NodeFunction(CString functionName, NodePtr node);
        virtual double Calculate() const;

    private:
        CString m_functionName;
        NodePtr m_pNode;
    };

}


