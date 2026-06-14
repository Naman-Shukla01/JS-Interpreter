// Palindrome Checker Example
// Demonstrates string manipulation, regular expressions, and logical comparisons

function isPalindrome(val) {
    // Convert to string, lowercase, and remove non-alphanumeric characters
    const cleanStr = val.toString().toLowerCase().replace(/[^a-z0-9]/g, "");
    
    // Reverse the string using array split-reverse-join
    const reversed = cleanStr.split("").reverse().join("");
    
    const result = (cleanStr === reversed);
    console.log(`"${val}" -> clean: "${cleanStr}" -> reversed: "${reversed}" -> isPalindrome? ${result}`);
    return result;
}

console.log("--- Palindrome Checker ---");
isPalindrome("racecar");
isPalindrome("A man, a plan, a canal: Panama");
isPalindrome("hello");
isPalindrome(12321);
isPalindrome(12345);
