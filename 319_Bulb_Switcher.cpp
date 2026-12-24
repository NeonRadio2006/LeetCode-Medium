class Solution {
public:
    // The ith bulb will get toggled in the jth round iff j is a divisor of i
    // Since every bulb starts as turned off, so if we toggle it even times it will remain turned off and if we toggle it odd times it will be turned on after the nth round
    // Now divisors for a number form in pairs so the number of divisors are even except for numbers which are perfect square
    // Hence only the bulbs which are in positions which is a perfect square eill be turned on
    // Number of perfect squares lesser than or equal to n is floor of root of n
    int bulbSwitch(int n) {
        return floor(sqrt(n));
    }
};
