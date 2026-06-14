// Complex Example 5: ES6 Classes and Inheritance Simulation
// Covers ES6 classes, getters/setters, inheritance, static methods, and prototype checks.

class Shape {
    constructor(name) {
        this.name = name;
    }

    // Static method
    static description() {
        return "Shapes represent geometry structures.";
    }

    // Getter
    get info() {
        return `Shape: ${this.name}`;
    }

    // Method to be overridden
    calculateArea() {
        return 0;
    }
}

class Rectangle extends Shape {
    constructor(width, height) {
        super("Rectangle");
        this._width = width;
        this._height = height;
    }

    // Getters and Setters
    get width() { return this._width; }
    set width(value) {
        if (value <= 0) throw new Error("Width must be positive");
        this._width = value;
    }

    get height() { return this._height; }
    set height(value) {
        if (value <= 0) throw new Error("Height must be positive");
        this._height = value;
    }

    // Overriding method
    calculateArea() {
        return this._width * this._height;
    }

    // Overriding getter
    get info() {
        return `${super.info} (${this.width}x${this.height})`;
    }
}

console.log("Shape static description:", Shape.description());

const rect = new Rectangle(10, 5);
console.log(rect.info);
console.log("Area of Rectangle:", rect.calculateArea());

// Modify using setter
rect.width = 15;
console.log("Updated Rectangle width via setter:", rect.width);
console.log("New Area:", rect.calculateArea());

// Inheritance and prototype checks
console.log("rect instanceof Rectangle?", rect instanceof Rectangle);
console.log("rect instanceof Shape?", rect instanceof Shape);
console.log("Prototype of rect:", Object.getPrototypeOf(rect).constructor.name);
