/////////////////////////////
// Enums.h
//

#pragma once

namespace Calculation
{
    // Declare a function pointer for the math functions.
    using PFunction = double (*)(double);

    enum class eToken
    {
        tNumber,
        tPlus,
        tMinus,
        tMultiply,
        tDivide,
        tPower,
        tVariable,
        tFunction,
        tEqual,
        tLeftParenth,
        tRightParenth,
        tUnknown,
        tEnd
    };

    enum class eStatus
    {
        stERROR,
        stOK,                  // Invalid sequence of numbers and operators
        stOVERFLOW             // Infinity, or invalid function argument
    };

} // namespace Calculation

