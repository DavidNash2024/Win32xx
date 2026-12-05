/////////////////////////////
// Table.h:
//

#pragma once

namespace Calculation
{
    /////////////////////////////
    // A table of math functions.
    //
    class FunctionTable
    {
    public:
        FunctionTable();
        ~FunctionTable();
        PFunction GetFunction(const CString& functionName);
        bool      IsFunction(const CString& functionName);

    private:
        static double cotan(double x);

        std::map<CString, PFunction> m_functions;
    };


    //////////////////////////////////////////////////////
    // This class provides a table of symbols.  Used for variables
    // e.g. x, and constants such as pi (3.141592654) and e (2.718281828).
    // Each symbol has a defined value.
    class SymbolTable
    {
    public:
        SymbolTable();
        ~SymbolTable();

        bool IsSymbol(const CString& symbol);
        double GetValue(const CString& symbol) const;
        void SetValue(const CString& symbol, double value);

    private:
        std::map<CString, double> m_symbolMap;
    };

} // namespace Calculation

