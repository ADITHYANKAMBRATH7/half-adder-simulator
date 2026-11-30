/**
 * ==========================================================================
 * HALF ADDER SIMULATOR - JAVASCRIPT LOGIC ENGINE (script.js)
 * ==========================================================================
 */

// 1. Array Data Structure: Terminal binary inputs [A, B]
let inputValues = [0, 0];

// 2. Truth Table Array Data Structure: Immutable 4-state table
const TRUTH_TABLE = [
    { a: 0, b: 0, sum: 0, carry: 0, bin: "00₂", dec: 0 },
    { a: 0, b: 1, sum: 1, carry: 0, bin: "01₂", dec: 1 },
    { a: 1, b: 0, sum: 1, carry: 0, bin: "01₂", dec: 1 },
    { a: 1, b: 1, sum: 0, carry: 1, bin: "10₂", dec: 2 }
];

// 3. Object Data Structure: Holds latest calculation telemetry
let currentCalculation = {
    inputA: 0,
    inputB: 0,
    sum: 0,
    carry: 0,
    decimalResult: 0,
    timestamp: null
};

/**
 * Toggle Terminal Bit (A or B)
 */
function toggleBit(terminal) {
    const idx = (terminal === 'A') ? 0 : 1;
    inputValues[idx] = (inputValues[idx] === 0) ? 1 : 0;
    evaluateCircuit();
}

/**
 * Evaluate Half Adder Circuit & Refresh UI
 */
function evaluateCircuit() {
    const bitA = inputValues[0];
    const bitB = inputValues[1];

    // Boolean Logic Expressions
    const sum = bitA ^ bitB;   // XOR Gate for Sum
    const carry = bitA & bitB; // AND Gate for Carry
    const dec = (carry * 2) + sum;

    // Update Object Data Structure
    currentCalculation = {
        inputA: bitA,
        inputB: bitB,
        sum: sum,
        carry: carry,
        decimalResult: dec,
        timestamp: new Date()
    };

    // Update Input Buttons
    const btnA = document.getElementById('btnA');
    btnA.innerText = bitA;
    btnA.classList.toggle('on', bitA === 1);
    document.getElementById('cardA').classList.toggle('active-high', bitA === 1);

    const btnB = document.getElementById('btnB');
    btnB.innerText = bitB;
    btnB.classList.toggle('on', bitB === 1);
    document.getElementById('cardB').classList.toggle('active-high', bitB === 1);

    // Update Output Badges
    const digitSum = document.getElementById('digitSum');
    digitSum.innerText = sum;
    digitSum.classList.toggle('sum-lit', sum === 1);
    document.getElementById('cardSum').classList.toggle('sum-lit-card', sum === 1);

    const digitCarry = document.getElementById('digitCarry');
    digitCarry.innerText = carry;
    digitCarry.classList.toggle('carry-lit', carry === 1);
    document.getElementById('cardCarry').classList.toggle('carry-lit-card', carry === 1);

    // Update Signal Wire Glows
    document.getElementById('pathA_XOR').setAttribute('stroke', bitA ? '#38bdf8' : '#334155');
    document.getElementById('pathA_AND').setAttribute('stroke', bitA ? '#38bdf8' : '#334155');
    document.getElementById('pathB_AND').setAttribute('stroke', bitB ? '#38bdf8' : '#334155');
    document.getElementById('pathB_XOR').setAttribute('stroke', bitB ? '#38bdf8' : '#334155');
    document.getElementById('pathSumOut').setAttribute('stroke', sum ? '#38bdf8' : '#334155');
    document.getElementById('pathCarryOut').setAttribute('stroke', carry ? '#10b981' : '#334155');

    // Update Formula Banner
    document.getElementById('statePill').innerText = `A = ${bitA}, B = ${bitB}`;
    document.getElementById('formulaVal').innerText = `${bitA} + ${bitB} = ${carry}${sum}₂ (Decimal ${dec})`;

    // Re-render Truth Table with Highlighted Row
    renderTruthTable();
}

/**
 * Render Truth Table Rows & Dynamic Active Highlight
 */
function renderTruthTable() {
    const bitA = inputValues[0];
    const bitB = inputValues[1];
    const tbody = document.getElementById('truthTableBody');

    tbody.innerHTML = TRUTH_TABLE.map((row, idx) => {
        const isActive = (row.a === bitA && row.b === bitB);
        return `
            <tr class="${isActive ? 'active-row' : ''}">
                <td>Row ${idx + 1} ${isActive ? '👉 [ACTIVE]' : ''}</td>
                <td>${row.a}</td>
                <td>${row.b}</td>
                <td><strong style="color:#38bdf8;">${row.sum}</strong></td>
                <td><strong style="color:#34d399;">${row.carry}</strong></td>
                <td><code>${row.bin}</code></td>
                <td>${row.dec}</td>
            </tr>
        `;
    }).join('');
}

// Initialize on window load
window.onload = function() {
    evaluateCircuit();
};
