#include "NumericAutomaton.hpp"
#include <cctype>

NumericAutomaton::NumericAutomaton() : currentState(State::START) {}

void NumericAutomaton::reset() {
    currentState = State::START;
}

bool NumericAutomaton::isAccepting() const {
    return currentState == State::INTEGER || 
           currentState == State::FRACTION || 
           currentState == State::EXP_DIGIT;
}

void NumericAutomaton::transition(char c) {
    switch (currentState) {
        case State::START:
            if (std::isdigit(c)) currentState = State::INTEGER;
            else currentState = State::INVALID;
            break;

        case State::INTEGER:
            if (std::isdigit(c)) currentState = State::INTEGER;
            else if (c == '.') currentState = State::POINT;
            else if (c == 'E' || c == 'e') currentState = State::EXPONENT;
            else currentState = State::INVALID;
            break;

        case State::POINT:
            if (std::isdigit(c)) currentState = State::FRACTION;
            else currentState = State::INVALID;
            break;

        case State::FRACTION:
            if (std::isdigit(c)) currentState = State::FRACTION;
            else if (c == 'E' || c == 'e') currentState = State::EXPONENT;
            else currentState = State::INVALID;
            break;

        case State::EXPONENT:
            if (std::isdigit(c)) currentState = State::EXP_DIGIT;
            else if (c == '+' || c == '-') currentState = State::EXP_SIGN;
            else currentState = State::INVALID;
            break;

        case State::EXP_SIGN:
            if (std::isdigit(c)) currentState = State::EXP_DIGIT;
            else currentState = State::INVALID;
            break;

        case State::EXP_DIGIT:
            if (std::isdigit(c)) currentState = State::EXP_DIGIT;
            else currentState = State::INVALID;
            break;

        case State::INVALID:
            // Remain in INVALID once reached
            break;
    }
}

bool NumericAutomaton::validate(const std::string& input) {
    reset();
    if (input.empty()) return false;
    
    for (char c : input) {
        transition(c);
        if (currentState == State::INVALID) return false;
    }
    
    return isAccepting();
}
