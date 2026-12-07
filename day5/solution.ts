import fs from 'node:fs';
import { argv, exit } from 'node:process';
// this script is to be run with node.js (or Deno)

// set for 3 to limit button presses to just three (for part one), -1 for unlimited combinations (for part two)
const BUTTON_PRESSES_COUNT = 3;

const input_file_path = argv.length >= 3 ? argv[2] : "./input.txt";

let buttons_str: string;
try {
    buttons_str = fs.readFileSync(input_file_path, {flag: "r", encoding: "utf-8"});
} catch (err) {
    console.error(err);
    exit(1);
}

const buttons_actions: Array<(n:number)=>number> = [];

for (const [_, digit1, op, digit2] of buttons_str.matchAll(/\[(\d+)?(\*|\/|->|oct|bksp)?(\d+)?\]/g)) {
    switch (op) {
        case '*':
            buttons_actions.push(n => n * parseInt(digit2));
            break;
        case '/':
            buttons_actions.push(n => Math.floor(n / parseInt(digit2)));
            break;
        case '->':
            buttons_actions.push(n => replaceDigits(n, parseInt(digit1), parseInt(digit2)));
            break;
        case 'oct':
            buttons_actions.push(toOctal);
            break;
        case 'bksp':
            buttons_actions.push(deleteDigit);
            break;
        default:
            buttons_actions.push(n => appendDigit(n, parseInt(digit1)));
    }
}

const all_possible_numbers = new Set<number>;
all_possible_numbers.add(0);

const possible_states = [0];

let count = BUTTON_PRESSES_COUNT;
while (count != 0 && possible_states.length > 0) {
    const current_states = possible_states.splice(0);
    for (const current_number of current_states) {
        for (const btn_fn of buttons_actions) {
            const new_number = btn_fn(current_number);
            if (new_number <= 9999 && !all_possible_numbers.has(new_number)) {
                all_possible_numbers.add(new_number);
                possible_states.push(new_number);
            }
        }
    }
    count -= 1;
}

let result = 0;

for (const n of all_possible_numbers) {
    result += n;
}

console.log(result);


/* helper functions for button actions */

function appendDigit(n: number, digit: number) {
    return n * 10 + digit;
}

function replaceDigits(n: number, from: number, to: number) {
    if (from < 0 || from > 9 || to < 0 || to > 9) return -1;
    return parseInt(n.toString().replaceAll(from.toString(), to.toString()));
}

function toOctal(n: number) {
    return parseInt(n.toString(8));
}

function deleteDigit(n: number) {
    return Math.floor(n / 10);
}
