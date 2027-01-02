
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const vm = require("node:vm");

const html = fs.readFileSync(
    path.join(
        __dirname,
        "../firmware/include/services/WebPage.hpp"
    ),
    "utf8"
);

// Pobranie obu fragmentów JavaScript.
const scripts = [...html.matchAll(
    /<script>([\s\S]*?)<\/script>/g
)];

assert.equal(scripts.length, 2);

// Sprawdzenie składni obu skryptów.
for (const script of scripts) {
    new vm.Script(script[1]);
}

// Uruchomienie pierwszego skryptu.
const context = vm.createContext({});

vm.runInContext(scripts[0][1], context);

// TEST 1: poprawny magazyn.
const data = Array.from(
    { length: 16 },
    (_, i) => i === 4
        ? "5: Papryka [04B2C708]"
        : `${i + 1}: PUSTE`
).join("\n");

const inventory = context.parseInventory(data);

assert.equal(inventory.length, 16);
assert.equal(inventory[4].name, "Papryka");
assert.equal(inventory[4].uid, "04B2C708");
assert.equal(inventory[0].name, "");

console.log("PASS: Inventory");

// TEST 2: niepoprawny magazyn.
assert.throws(() =>
    context.parseInventory("5: Papryka")
);

assert.throws(() =>
    context.parseInventory("1: PUSTE")
);

assert.throws(() =>
    context.parseInventory(data + "\n1: PUSTE")
);

console.log("PASS: Invalid inventory");

// TEST 3: poprawny przepis.
const recipe = context.parseRecipe(
    "Papryka|2|g\nPieprz|1/2|lyzeczka\n"
);

assert.equal(recipe.length, 2);
assert.equal(recipe[0].name, "Papryka");
assert.equal(recipe[0].amount, "2");
assert.equal(recipe[1].amount, "1/2");

assert.equal(context.parseRecipe("").length, 0);

console.log("PASS: Recipe");

// TEST 4: niepoprawny przepis.
assert.throws(() =>
    context.parseRecipe("Papryka|2")
);

console.log("PASS: Invalid recipe");

// TEST 5: stan urządzenia.
assert.equal(
    context.parseState("State: IDLE"),
    "IDLE"
);

assert.equal(
    context.parseState("State: WAITING_RETURN"),
    "WAITING_RETURN"
);

assert.equal(
    context.parseState("State: FAULT"),
    "FAULT"
);

assert.equal(
    context.parseState("Invalid data"),
    "UNKNOWN"
);

console.log("PASS: Device state");

// TEST 6: polecenia głosowe.
const voice = text => context.voiceCommand(
    text,
    ["Sol", "Pieprz czarny"],
    ["Pizza"]
);

assert.equal(
    voice("Podaj sól."),
    "select Sol"
);

console.log("PASS: Voice polish characters");

assert.equal(
    voice("PODAJ  pieprz czarny"),
    "select Pieprz czarny"
);

console.log("PASS: Voice multiple words");

assert.equal(
    voice("Sprawdź przepis pizza"),
    "recipe check Pizza"
);

console.log("PASS: Voice recipe check");

assert.throws(
    () => voice("Usuń sól"),
    /Nieznane/
);

console.log("PASS: Invalid voice command");

assert.throws(
    () => voice("Podaj oregano"),
    /Nie znaleziono/
);

console.log("PASS: Missing voice ingredient");

assert.throws(
    () => context.voiceCommand(
        "Podaj sól",
        ["Sol", "Sól"],
        []
    ),
    /Niejednoznaczna/
);

console.log("PASS: Ambiguous voice command");

console.log("All 11 web tests passed.");


