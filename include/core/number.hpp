#pragma once

namespace Addon {
    class Accumulator {
    public:
        Accumulator() = default;

        double add(double value);

        double subtract(double value);

        double multiply(double value);

        double divide(double value);

        void reset();

        double get() const;

    private:
        double result_{};
    };
}