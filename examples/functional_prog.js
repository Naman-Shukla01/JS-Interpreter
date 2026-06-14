// Complex Example 1: Functional Programming
// Covers currying, function composition, higher-order functions, and map/filter/reduce.

const double = x => x * 2;
const square = x => x * x;
const isEven = x => x % 2 === 0;

// Currying helper
const curry = (fn) => {
    return function curried(...args) {
        if (args.length >= fn.length) {
            return fn.apply(this, args);
        } else {
            return function(...args2) {
                return curried.apply(this, args.concat(args2));
            };
        }
    };
};

// Composition helper
const compose = (...fns) => (x) => fns.reduceRight((acc, fn) => fn(acc), x);

// Multi-argument function to curry
const addThree = (a, b, c) => a + b + c;
const curriedAddThree = curry(addThree);

console.log("Curried Add (partially applied):", curriedAddThree(1)(2)(3));
console.log("Curried Add (partially applied 2):", curriedAddThree(1, 2)(3));

// Composing double and square: square(double(x))
const doubleThenSquare = compose(square, double);
console.log("doubleThenSquare(3) = square(2 * 3) =", doubleThenSquare(3));

// Complex processing pipeline
const numbers = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10];
const pipeline = compose(
    (arr) => arr.reduce((acc, x) => acc + x, 0), // Sum
    (arr) => arr.filter(isEven),                 // Keep evens
    (arr) => arr.map(doubleThenSquare)           // Double and square
);

console.log("Pipeline result on [1..10]:", pipeline(numbers));
