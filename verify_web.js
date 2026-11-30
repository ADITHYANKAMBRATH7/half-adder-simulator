// Automated Verification Script for index.html Logic Engine
const fs = require('fs');
const path = require('path');

const htmlContent = fs.readFileSync(path.join(__dirname, 'index.html'), 'utf8');

// Simple DOM Mock
class MockElement {
    constructor(id) {
        this.id = id;
        this.innerText = '';
        this.innerHTML = '';
        this.value = '';
        const set = new Set();
        this.classList = {
            add: (c) => set.add(c),
            remove: (c) => set.delete(c),
            contains: (c) => set.has(c),
            toggle: (c, force) => {
                if (force === undefined) {
                    if (set.has(c)) set.delete(c);
                    else set.add(c);
                } else if (force) {
                    set.add(c);
                } else {
                    set.delete(c);
                }
            }
        };
        this.attributes = {};
    }
    setAttribute(name, val) { this.attributes[name] = val; }
    getAttribute(name) { return this.attributes[name]; }
}

const elements = {};
function getElem(id) {
    if (!elements[id]) elements[id] = new MockElement(id);
    return elements[id];
}

const mockDocument = {
    getElementById: (id) => getElem(id),
    querySelectorAll: (sel) => []
};

// Extract JS from htmlContent
const scriptMatch = htmlContent.match(/<script>([\s\S]*?)<\/script>/);
if (!scriptMatch) {
    console.error("FAIL: No script tag found in index.html");
    process.exit(1);
}

const scriptCode = scriptMatch[1];

// Run the script in a sandbox context
const vm = require('vm');
const context = {
    document: mockDocument,
    window: {},
    alert: (msg) => console.log("[ALERT TRIGGERED]:", msg),
    console: console
};
vm.createContext(context);
vm.runInContext(scriptCode, context);

function getVm(varName) {
    return vm.runInContext(varName, context);
}

console.log("--- 1. Initial State Check ---");
context.window.onload();
console.log("Input A:", getVm('inputA'), "Input B:", getVm('inputB'));
console.log("valSum:", getElem('valSum').innerText, "valCarry:", getElem('valCarry').innerText);
if (String(getElem('valSum').innerText) !== '0' || String(getElem('valCarry').innerText) !== '0') {
    throw new Error("Initial state mismatch!");
}

console.log("--- 2. Toggle Input A -> 1 ---");
context.toggleInput('A');
console.log("Input A:", getVm('inputA'), "Input B:", getVm('inputB'));
console.log("valSum:", getElem('valSum').innerText, "valCarry:", getElem('valCarry').innerText);
if (String(getElem('valSum').innerText) !== '1' || String(getElem('valCarry').innerText) !== '0') {
    throw new Error("Toggle A mismatch! Expected Sum=1, Carry=0");
}

console.log("--- 3. Toggle Input B -> 1 (Both 1) ---");
context.toggleInput('B');
console.log("Input A:", getVm('inputA'), "Input B:", getVm('inputB'));
console.log("valSum:", getElem('valSum').innerText, "valCarry:", getElem('valCarry').innerText);
if (String(getElem('valSum').innerText) !== '0' || String(getElem('valCarry').innerText) !== '1') {
    throw new Error("Toggle B mismatch! Expected Sum=0, Carry=1");
}

console.log("--- 4. Direct Calculation & Stack Push ---");
context.executeCalculation();
console.log("Undo Stack Size:", getVm('undoStack.length'));
console.log("History List Size:", getVm('historyList.length'));
if (getVm('undoStack.length') !== 1 || getVm('historyList.length') !== 1) {
    throw new Error("Execution logging failed!");
}
const topRecord = getVm('undoStack[undoStack.length - 1]');
console.log("Logged Record:", topRecord);

console.log("--- 5. Batch Queue Enqueue (2 items) ---");
context.toggleInput('A'); // A=0, B=1
context.enqueueRequest();
context.toggleInput('B'); // A=0, B=0
context.enqueueRequest();
console.log("Batch Queue Size:", getVm('batchQueue.length'));
if (getVm('batchQueue.length') !== 2) {
    throw new Error("Enqueue failed!");
}

console.log("--- 6. Process FIFO Queue ---");
context.processQueue();
console.log("Batch Queue Size after processing:", getVm('batchQueue.length'));
console.log("Undo Stack Size after queue processing:", getVm('undoStack.length'));
console.log("History List Size after queue processing:", getVm('historyList.length'));
if (getVm('batchQueue.length') !== 0 || getVm('undoStack.length') !== 3 || getVm('historyList.length') !== 3) {
    throw new Error("Queue processing count mismatch!");
}

console.log("--- 7. Undo Operation (POP) ---");
context.undoLast();
console.log("Undo Stack Size after Undo:", getVm('undoStack.length'));
console.log("History List Size after Undo:", getVm('historyList.length'));
if (getVm('undoStack.length') !== 2 || getVm('historyList.length') !== 2) {
    throw new Error("Undo synchronization mismatch!");
}

console.log("--- 8. Truth Table Verification ---");
context.renderTruthTable();
const tbodyHtml = getElem('truthTableBody').innerHTML;
if (!tbodyHtml.includes('Row 1') || !tbodyHtml.includes('Row 4')) {
    throw new Error("Truth table rendering failed!");
}

console.log("\n=======================================================");
console.log("ALL 8 VERIFICATION CHECKS PASSED SUCCESSFULLY (100% OK)");
console.log("=======================================================");
