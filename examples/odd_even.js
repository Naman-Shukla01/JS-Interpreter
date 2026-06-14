// Odd/Even Checker Example
// Demonstrates conditionals, functions, and standard console.log usage

function checkOddEven(num) {
    if (num % 2 === 0) {
        console.log(num + " is even");
    } else {
        console.log(num + " is odd");
    }
}

console.log("--- Odd/Even Checker ---");
checkOddEven(5);
checkOddEven(10);
checkOddEven(0);
checkOddEven(-3);
