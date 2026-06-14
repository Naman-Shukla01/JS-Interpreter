// Complex Example 3: Matrix Operations
// Covers 2D arrays, matrix multiplication, array transformations, map, and reduce.

function createMatrix(rows, cols, initialValFn) {
    return Array.from({ length: rows }, (_, r) => 
        Array.from({ length: cols }, (_, c) => initialValFn(r, c))
    );
}

function multiplyMatrices(A, B) {
    const rowsA = A.length;
    const colsA = A[0].length;
    const rowsB = B.length;
    const colsB = B[0].length;

    if (colsA !== rowsB) {
        throw new Error("Matrix dimensions incompatible for multiplication.");
    }

    // Multiply matrices
    return createMatrix(rowsA, colsB, (r, c) => {
        let sum = 0;
        for (let k = 0; k < colsA; k++) {
            sum += A[r][k] * B[k][c];
        }
        return sum;
    });
}

const A = createMatrix(2, 3, (r, c) => r + c + 1); // [[1, 2, 3], [2, 3, 4]]
const B = createMatrix(3, 2, (r, c) => (r * 2) + c); // [[0, 1], [2, 3], [4, 5]]

console.log("Matrix A:", A);
console.log("Matrix B:", B);

try {
    const C = multiplyMatrices(A, B);
    console.log("Product Matrix C (A * B):", C);
    
    // Flatten and sum values using reduce
    const sumC = C.flat().reduce((sum, val) => sum + val, 0);
    console.log("Sum of elements in Matrix C:", sumC);
} catch (e) {
    console.error("Error:", e.message);
}
