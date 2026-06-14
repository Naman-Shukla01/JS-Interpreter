// Complex Example 7: Date Operations and Formatting
// Covers Date object creation, parsing, date arithmetic, leap years, and time conversions.

function getDaysBetween(date1, date2) {
    const msPerDay = 24 * 60 * 60 * 1000;
    return Math.round(Math.abs(date2 - date1) / msPerDay);
}

function addDays(date, days) {
    const result = new Date(date);
    result.setDate(result.getDate() + days);
    return result;
}

function isLeapYear(year) {
    // A leap year is divisible by 4, but not by 100 unless also divisible by 400
    return (year % 4 === 0 && year % 100 !== 0) || (year % 400 === 0);
}

function formatLocalDate(date) {
    const year = date.getFullYear();
    const month = String(date.getMonth() + 1).padStart(2, '0');
    const day = String(date.getDate()).padStart(2, '0');
    return `${year}-${month}-${day}`;
}

const today = new Date("2026-06-14T09:00:00Z");
const hackathonDeadline = new Date("2026-06-25T18:00:00Z");

console.log("Current date: ", formatLocalDate(today));
console.log("Hackathon Deadline: ", formatLocalDate(hackathonDeadline));

const daysLeft = getDaysBetween(today, hackathonDeadline);
console.log(`Days remaining for Hackathon: ${daysLeft} days`);

const extendedDeadline = addDays(hackathonDeadline, 5);
console.log("Extended deadline (+5 days): ", formatLocalDate(extendedDeadline));

const yearsToCheck = [2000, 2020, 2021, 2026, 2100];
for (const y of yearsToCheck) {
    console.log(`Is ${y} a leap year? ${isLeapYear(y)}`);
}
