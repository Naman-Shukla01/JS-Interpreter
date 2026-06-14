// Triangle Pattern Example
// Demonstrates nested for loops and string concatenation

function printTriangle(rows) {
    console.log("Printing a triangle with " + rows + " rows:");
    for (let i = 1; i <= rows; i++) {
        let line = "";
        for (let j = 1; j <= i; j++) {
            line += "*";
        }
        console.log(line);
    }
}

console.log("--- Triangle Pattern ---");
printTriangle(5);
printTriangle(3);
