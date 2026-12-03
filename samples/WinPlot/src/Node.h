/////////////////////////////
// Node.h:
//

#pragma once

namespace Calc
{

    ///////////////////////////////////////////////////////////////////////
    // Node is the parent class of all nodes
    // The member function Calc is a pure virtual function. This makes Node
    // an abstract class, so no instances of can be made of this class.
    // Classes inherited from this must implement the Calc function.
    class Node
    {
    public:
        Node() {}
        virtual double Calc() const = 0;
        virtual ~Node() {}
    private:
        Node& operator=(const Node&) = delete;
    };

    using NodePtr = std::unique_ptr<Node>;

    /////////////////////////////////////////////////////////////////////////
    // A node type that holds a simple number, but not a variable or constant
    // from the SymbolTable.
    class Node_Number : public Node
    {
    public:
        Node_Number(double Number);
        virtual double Calc() const;
        virtual ~Node_Number() {}

    private:
        const double m_number;
    };


    ///////////////////////////////////////////////////////////////////////////
    // A branch node has one or more leaf nodes. All leaves will have the same
    // precedence, so a branch will combine add with subtract, or multiply with
    // divide, but not add with multiply.
    // Each leaf will in turn be either a branch node, a number node, a
    // variable node or a function node.
    class Node_Branch : public Node
    {
    public:
        explicit Node_Branch(NodePtr node)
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
        virtual double Calc() const;

    private:
        std::vector<NodePtr> m_leaves;
        std::vector<eToken>  m_tokens;
    };


    //////////////////////////////////////////
    // Retrieves values from the symbol table.
    class Node_Variable : public Node
    {
    public:
        Node_Variable(SymbolTable& symTab, const CString& symbol);
        virtual ~Node_Variable() {}
        virtual double Calc() const;

    private:
        const SymbolTable& m_symTab;
        CString m_symbol;
    };


    ////////////////////////////////////////////////////
    // Assigns the value of an expression to a variable.
    class Node_Assign : public Node
    {
    public:
        Node_Assign(NodePtr node, SymbolTable& symTab, const CString& symbol);
        virtual double Calc() const;

    private:
        NodePtr m_node;
        SymbolTable& m_symTab;
        CString m_symbol;
    };


    //////////////////////////////////////////////////////////////
    // Calls a math function on the expression pointed to by node.
    class Node_Function : public Node
    {
    public:
        Node_Function(CString funName, NodePtr node);
        virtual double Calc() const;

    private:
        CString m_funcName;
        NodePtr m_pNode;
    };

}


