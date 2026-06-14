// Complex Example 2: Memoized Recursion
// Covers recursion, closures, dynamic caching, and high-order execution timers.

function memoize(fn) {
    const cache = {};
    return function(...args) {
        const key = JSON.stringify(args);
        if (key in cache) {
            return cache[key];
        }
        const result = fn.apply(this, args);
        cache[key] = result;
        return result;
    };
}

// Slow Fibonacci function
const fib = memoize(function(n) {
    if (n <= 1) return n;
    return fib(n - 1) + fib(n - 2);
});

// Timer utility
function measurePerformance(name, fn, ...args) {
    const start = Date.now();
    const result = fn(...args);
    const end = Date.now();
    console.log(`${name} result: ${result} (took ${end - start}ms)`);
    return result;
}

console.log("Evaluating Fibonacci numbers with memoization:");
// First run - populates cache
measurePerformance("Fib(40) - Cold Run", fib, 40);
// Second run - uses cache (instant)
measurePerformance("Fib(40) - Hot Run", fib, 40);
measurePerformance("Fib(45) - Extended Run", fib, 45);
