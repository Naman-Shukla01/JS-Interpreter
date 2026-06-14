// Array and String Reversal Example
// Demonstrates arrays, loops, the spread operator, and built-in array/string methods

function reverseArrayBuiltin(arr) {
    // We clone the array using the spread operator to avoid modifying the original array
    return [...arr].reverse();
}

function reverseArrayManual(arr) {
    const reversed = [];
    for (let i = arr.length - 1; i >= 0; i--) {
        reversed.push(arr[i]);
    }
    return reversed;
}

function reverseString(str) {
    return str.split("").reverse().join("");
}

console.log("--- Array & String Reversal ---");
const nums = [10, 20, 30, 40, 50];
console.log("Original Array: ", nums);
console.log("Reversed (Built-in): ", reverseArrayBuiltin(nums));
console.log("Reversed (Manual Loop): ", reverseArrayManual(nums));

const word = "Antigravity";
console.log("Original String: ", word);
console.log("Reversed String: ", reverseString(word));
