// Armstrong Number Checker Example
// Demonstrates while loops, Math object, type coercion, and arithmetic operations
// An Armstrong number is equal to the sum of its own digits each raised to the power of the number of digits.

function isArmstrong(num) {
    let temp = num;
    let sum = 0;
    const digits = num.toString().length;

    while (temp > 0) {
        let remainder = temp % 10;
        sum += Math.pow(remainder, digits);
        temp = Math.floor(temp / 10);
    }

    const result = (sum === num);
    if (result) {
        console.log(num + " is an Armstrong number");
    } else {
        console.log(num + " is NOT an Armstrong number");
    }
    return result;
}

console.log("--- Armstrong Number Checker ---");
isArmstrong(153);  // 1^3 + 5^3 + 3^3 = 1 + 125 + 27 = 153 (Armstrong)
isArmstrong(370);  // 3^3 + 7^3 + 0^3 = 27 + 343 + 0 = 370 (Armstrong)
isArmstrong(9474); // 9^4 + 4^4 + 7^4 + 4^4 = 6561 + 256 + 2401 + 256 = 9474 (Armstrong)
isArmstrong(123);  // 1^3 + 2^3 + 3^3 = 1 + 8 + 27 = 36 != 123 (Not Armstrong)
