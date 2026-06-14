#include "../src/runtime/Runtime.h"
#include "../src/runtime/Executor.h"
#include <iostream>
#include <string>
#include <vector>
#include <functional>

struct TestCase {
    std::string name;
    std::function<bool()> run;
};

// Assertion utility
#define ASSERT_JS_SUCCESS(runtime, code) \
    do { \
        if (!runtime::Executor::execute(runtime, code, "test.js")) { \
            std::cerr << "  FAIL: Expected code to run successfully, but it threw an error.\n"; \
            std::cerr << "  Code: " << code << "\n"; \
            return false; \
        } \
    } while(0)

#define ASSERT_JS_FAIL(runtime, code) \
    do { \
        if (runtime::Executor::execute(runtime, code, "test.js")) { \
            std::cerr << "  FAIL: Expected code to fail, but it succeeded.\n"; \
            std::cerr << "  Code: " << code << "\n"; \
            return false; \
        } \
    } while(0)

bool testVariables() {
    runtime::Runtime rt;
    ASSERT_JS_SUCCESS(rt, "const a = 10; let b = 20; var c = a + b; if (c !== 30) throw new Error('Variable mismatch');");
    ASSERT_JS_SUCCESS(rt, "const name = 'QuickJS'; let isCool = true; if (name !== 'QuickJS' || !isCool) throw new Error('Types mismatch');");
    return true;
}

bool testFunctions() {
    runtime::Runtime rt;
    ASSERT_JS_SUCCESS(rt, "function add(x, y) { return x + y; } if (add(5, 7) !== 12) throw new Error('Function mismatch');");
    ASSERT_JS_SUCCESS(rt, "const multiply = (x, y) => x * y; if (multiply(3, 4) !== 12) throw new Error('Arrow function mismatch');");
    return true;
}

bool testArrays() {
    runtime::Runtime rt;
    // Map, Filter, Reduce
    ASSERT_JS_SUCCESS(rt, R"(
        const nums = [1, 2, 3, 4, 5];
        const doubled = nums.map(x => x * 2);
        if (doubled[0] !== 2 || doubled[4] !== 10) throw new Error('map failed');

        const evens = nums.filter(x => x % 2 === 0);
        if (evens.length !== 2 || evens[0] !== 2 || evens[1] !== 4) throw new Error('filter failed');

        const sum = nums.reduce((acc, curr) => acc + curr, 0);
        if (sum !== 15) throw new Error('reduce failed');
    )");

    // Push, Pop, Shift, Unshift
    ASSERT_JS_SUCCESS(rt, R"(
        const arr = [];
        arr.push(1);
        arr.push(2);
        if (arr.length !== 2 || arr[0] !== 1 || arr[1] !== 2) throw new Error('push failed');
        
        const popped = arr.pop();
        if (popped !== 2 || arr.length !== 1) throw new Error('pop failed');

        arr.unshift(0);
        if (arr[0] !== 0 || arr.length !== 2) throw new Error('unshift failed');

        const shifted = arr.shift();
        if (shifted !== 0 || arr[0] !== 1) throw new Error('shift failed');
    )");

    // Find, Some, Every, Slice, Splice, Concat, Includes, IndexOf, Reverse, Sort
    ASSERT_JS_SUCCESS(rt, R"(
        const arr = [10, 20, 30, 40, 50];
        if (arr.find(x => x > 25) !== 30) throw new Error('find failed');
        if (!arr.some(x => x > 45)) throw new Error('some failed');
        if (arr.every(x => x > 5)) throw new Error('every failed');

        const sliced = arr.slice(1, 4);
        if (sliced.length !== 3 || sliced[0] !== 20 || sliced[2] !== 40) throw new Error('slice failed');

        const spliced = [...arr];
        spliced.splice(1, 2, 99);
        if (spliced[0] !== 10 || spliced[1] !== 99 || spliced[2] !== 40) throw new Error('splice failed');

        const concatenated = arr.concat([60, 70]);
        if (concatenated.length !== 7 || concatenated[5] !== 60) throw new Error('concat failed');

        if (!arr.includes(30) || arr.includes(99)) throw new Error('includes failed');
        if (arr.indexOf(30) !== 2 || arr.indexOf(99) !== -1) throw new Error('indexOf failed');

        const reversed = [...arr].reverse();
        if (reversed[0] !== 50 || reversed[4] !== 10) throw new Error('reverse failed');

        const unsorted = [5, 2, 8, 1];
        unsorted.sort((a, b) => a - b);
        if (unsorted[0] !== 1 || unsorted[3] !== 8) throw new Error('sort failed');
    )");
    return true;
}

bool testStrings() {
    runtime::Runtime rt;
    // Replace, ReplaceAll, Substring, Slice, Split, Trim, Case conversion, methods
    ASSERT_JS_SUCCESS(rt, R"(
        const str = "  QuickJS Engine  ";
        const trimmed = str.trim();
        if (trimmed !== "QuickJS Engine") throw new Error('trim failed');

        if (trimmed.toUpperCase() !== "QUICKJS ENGINE") throw new Error('toUpperCase failed');
        if (trimmed.toLowerCase() !== "quickjs engine") throw new Error('toLowerCase failed');

        const replaced = trimmed.replace("Engine", "Runtime");
        if (replaced !== "QuickJS Runtime") throw new Error('replace failed');

        const replacedAll = "abc-abc-abc".replaceAll("abc", "123");
        if (replacedAll !== "123-123-123") throw new Error('replaceAll failed');

        const sub = trimmed.substring(0, 7);
        if (sub !== "QuickJS") throw new Error('substring failed');

        const sliced = trimmed.slice(8);
        if (sliced !== "Engine") throw new Error('slice failed');

        const parts = trimmed.split(" ");
        if (parts.length !== 2 || parts[0] !== "QuickJS" || parts[1] !== "Engine") throw new Error('split failed');

        if (!trimmed.includes("JS") || trimmed.includes("Python")) throw new Error('includes failed');
        if (!trimmed.startsWith("Quick") || trimmed.startsWith("JS")) throw new Error('startsWith failed');
        if (!trimmed.endsWith("Engine") || trimmed.endsWith("Quick")) throw new Error('endsWith failed');
        if (trimmed.indexOf("JS") !== 5 || trimmed.indexOf("Node") !== -1) throw new Error('indexOf failed');
    )");
    return true;
}

bool testLoops() {
    runtime::Runtime rt;
    ASSERT_JS_SUCCESS(rt, R"(
        let count = 0;
        for (let i = 0; i < 10; i++) {
            count += i;
        }
        if (count !== 45) throw new Error('for loop failed');

        let val = 5;
        let fact = 1;
        while (val > 0) {
            fact *= val;
            val--;
        }
        if (fact !== 120) throw new Error('while loop failed');
    )");
    return true;
}

bool testObjects() {
    runtime::Runtime rt;
    ASSERT_JS_SUCCESS(rt, R"(
        const obj = {
            name: "Antigravity",
            version: 2.0,
            getInfo: function() {
                return this.name + " v" + this.version;
            }
        };
        if (obj.name !== "Antigravity") throw new Error('Object property read failed');
        if (obj.getInfo() !== "Antigravity v2.0") throw new Error('Object method failed');
    )");
    return true;
}

bool testErrorHandling() {
    runtime::Runtime rt;
    // Syntax errors
    ASSERT_JS_FAIL(rt, "const a = ;");
    // Undefined variables
    ASSERT_JS_FAIL(rt, "console.log(nonExistentVar);");
    // Invalid function calls
    ASSERT_JS_FAIL(rt, "const x = 10; x();");
    return true;
}

bool testMathAndDate() {
    runtime::Runtime rt;
    ASSERT_JS_SUCCESS(rt, R"(
        if (Math.abs(-5) !== 5) throw new Error('Math.abs failed');
        if (Math.sqrt(16) !== 4) throw new Error('Math.sqrt failed');
        if (Math.floor(4.7) !== 4) throw new Error('Math.floor failed');
        if (Math.pow(2, 3) !== 8) throw new Error('Math.pow failed');
        if (Math.max(1, 5, 3) !== 5) throw new Error('Math.max failed');
        if (Math.min(1, 5, 3) !== 1) throw new Error('Math.min failed');
    )");

    ASSERT_JS_SUCCESS(rt, R"(
        const date = new Date(1700000000000); // 2023-11-14 UTC
        if (isNaN(date.getTime())) throw new Error('Date instantiation failed');
    )");
    return true;
}

bool testSpreadRest() {
    runtime::Runtime rt;
    // Spread operator for arrays and objects, rest parameters for functions
    ASSERT_JS_SUCCESS(rt, R"(
        const arr1 = [1, 2];
        const arr2 = [...arr1, 3, 4];
        if (arr2.length !== 4 || arr2[2] !== 3) throw new Error('Array spread failed');

        const obj1 = { a: 1, b: 2 };
        const obj2 = { ...obj1, c: 3 };
        if (obj2.a !== 1 || obj2.c !== 3) throw new Error('Object spread failed');

        function sumAll(...args) {
            return args.reduce((acc, c) => acc + c, 0);
        }
        if (sumAll(1, 2, 3, 4) !== 10) throw new Error('Rest parameters failed');
    )");
    return true;
}

bool testTypeCoercion() {
    runtime::Runtime rt;
    ASSERT_JS_SUCCESS(rt, R"(
        if ((5 + "5") !== "55") throw new Error('Number + String coercion failed');
        if ((+"42") !== 42) throw new Error('Unary plus coercion failed');
        if ((!"hello") !== false) throw new Error('Logical NOT coercion failed');
        if ((true + true) !== 2) throw new Error('Boolean arithmetic coercion failed');
    )");
    return true;
}

int main() {
    std::vector<TestCase> testCases = {
        {"Variables & Declarations", testVariables},
        {"Functions & Callbacks", testFunctions},
        {"Arrays & Array Methods", testArrays},
        {"Strings & String Methods", testStrings},
        {"Control Flow Loops", testLoops},
        {"Object Literals", testObjects},
        {"Error Handling & Diagnostics", testErrorHandling},
        {"Math & Date Standard Objects", testMathAndDate},
        {"Spread & Rest Operators", testSpreadRest},
        {"Implicit Type Coercion", testTypeCoercion}
    };

    std::cout << "\n=== Running JavaScript Runtime Tests ===\n";
    int passed = 0;
    int failed = 0;

    for (const auto& tc : testCases) {
        std::cout << "[RUN] " << tc.name << "...\n";
        if (tc.run()) {
            std::cout << "  [PASS]\n";
            passed++;
        } else {
            std::cout << "  [FAIL]\n";
            failed++;
        }
    }

    std::cout << "\n=== Test Results ===\n";
    std::cout << "Total: " << testCases.size() << " | Passed: " << passed << " | Failed: " << failed << "\n";

    return (failed == 0) ? 0 : 1;
}
