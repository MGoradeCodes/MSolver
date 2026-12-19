# Procedure

Mainly, only a few a steps for the shunting yard algo


First keep the 2 main stacks( and queue) :
Output queue and the
Operator Stack

# Tokenize the expression:
    Such as Ex: 2 + 3 * (4+5)
    becomes: 
        Numerical(2);
        PLUS(+);
        Numerical(3);
        MULTIPLY(*);
        L_PAREN(();
        Numerical(4);
        PLUS(+);
        Numerical(5)
        R_PAREN());
        


# Shunting Yard Algorithm Procedure (Interesting bit)
*(May not explain well, but satsifactory)*

Each operator gets a precidence,  and according to the preciduce, each rule applies, on the operator, on how it shall be added to stack.

*Higher Precidency operators can stack on top of lower precidency operators.*
While if lower precidency operator is about to get pushed on the stack, and the top of stack is higher precidency operator, then the higher precidency operator **gets flushed into the output queue**, and the lower precidency operator takes the place.

*Flushing goes by > Operator stack --> Output queue*


Rules also depend on associativity, not just the precidence.
Such as left associativity, or the right associativity.

Loop through all tokens, and if numerical push it on output queue, and check with rules if an operator is encountered.
