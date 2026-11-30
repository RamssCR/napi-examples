#include "core/number.hpp"
#include <stdexcept>

namespace Addon {
    double Accumulator::add(const double value) {
        result_ += value;
        return result_;
    }

    double Accumulator::subtract(const double value) {
        result_ -= value;
        return result_;
    }

    double Accumulator::multiply(const double value) {
        result_ *= value;
        return result_;
    }

    double Accumulator::divide(const double value) {
        if (value == 0) throw std::invalid_argument{"Cannot perform division by zero"};

        result_ /= value;
        return result_;
    }

    void Accumulator::reset() { result_ = 0; }

    double Accumulator::get() const { return result_; }
}
