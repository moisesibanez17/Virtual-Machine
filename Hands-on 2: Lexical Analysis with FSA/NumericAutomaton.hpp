#ifndef NUMERIC_AUTOMATON_HPP
#define NUMERIC_AUTOMATON_HPP

#include <string>
#include <vector>

/**
 * @brief Represents a Deterministic Finite Automaton (DFA) for validating unsigned numbers.
 * 
 * The grammar supported is: number -> digit+ (. digit+)? (E [+-]? digit+)?
 */
class NumericAutomaton {
public:
    enum class State {
        START,          // State 0
        INTEGER,        // State 1 (Accepting)
        POINT,          // State 2
        FRACTION,       // State 3 (Accepting)
        EXPONENT,       // State 4
        EXP_SIGN,       // State 5
        EXP_DIGIT,      // State 6 (Accepting)
        INVALID         // Error State
    };

    NumericAutomaton();

    /**
     * @brief Validates if the input string is a valid unsigned number.
     * @param input The string to validate.
     * @return true if valid, false otherwise.
     */
    bool validate(const std::string& input);

private:
    State currentState;

    /**
     * @brief Transitions from the current state based on the input character.
     * @param c The input character.
     */
    void transition(char c);

    /**
     * @brief Checks if the current state is an accepting state.
     * @return true if accepting, false otherwise.
     */
    bool isAccepting() const;

    /**
     * @brief Resets the automaton to the start state.
     */
    void reset();
};

#endif // NUMERIC_AUTOMATON_HPP
