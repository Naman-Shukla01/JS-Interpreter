// Complex Example 8: Math and Statistics Calculator
// Covers math methods (sqrt, pow, floor, abs), array mapping, filtering, and reduction.

class Statistics {
    constructor(data) {
        if (!Array.isArray(data) || data.length === 0) {
            throw new Error("Data must be a non-empty array of numbers");
        }
        this.data = data.map(Number).filter(x => !isNaN(x));
    }

    get mean() {
        const sum = this.data.reduce((acc, val) => acc + val, 0);
        return sum / this.data.length;
    }

    get median() {
        const sorted = [...this.data].sort((a, b) => a - b);
        const mid = Math.floor(sorted.length / 2);
        if (sorted.length % 2 !== 0) {
            return sorted[mid];
        }
        return (sorted[mid - 1] + sorted[mid]) / 2;
    }

    get variance() {
        const avg = this.mean;
        const squareDiffs = this.data.map(val => Math.pow(val - avg, 2));
        const sumSquareDiffs = squareDiffs.reduce((acc, val) => acc + val, 0);
        return sumSquareDiffs / this.data.length;
    }

    get standardDeviation() {
        return Math.sqrt(this.variance);
    }

    summary() {
        return {
            count: this.data.length,
            mean: parseFloat(this.mean.toFixed(4)),
            median: this.median,
            variance: parseFloat(this.variance.toFixed(4)),
            stdDev: parseFloat(this.standardDeviation.toFixed(4))
        };
    }
}

const scores = [85, 90, 78, 92, 88, 76, 95, 89, 84, 82];
console.log("Analyzing Scores:", scores);

const stats = new Statistics(scores);
console.log("Statistics Summary:", stats.summary());
