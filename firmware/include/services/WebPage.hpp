#pragma once
#include <Arduino.h>

static const char WEB_PAGE[] PROGMEM = R"SCWEB(
<!DOCTYPE html>
<html lang="pl">
<head>
    <meta charset="UTF-8">
    <meta name="viewport"
          content="width=device-width, initial-scale=1">

    <title>SpiceCarousel</title>

    <style>
        * {
            box-sizing: border-box;
        }

        body {
            font-family: Arial, sans-serif;
            background: #f3f5f2;
            color: #26332a;
            max-width: 760px;
            margin: auto;
            padding: 16px;
        }

        h1 {
            margin-bottom: 4px;
        }

        h2 {
            margin-top: 0;
        }

        section {
            background: white;
            border: 1px solid #dde3dc;
            border-radius: 12px;
            padding: 16px;
            margin: 16px 0;
        }

        input, select, button {
            font: inherit;
            padding: 11px;
            border: 1px solid #cbd4ca;
            border-radius: 7px;
            width: 100%;
        }

        input, select {
            background: white;
            margin-bottom: 8px;
        }

        button {
            background: #426449;
            color: white;
            cursor: pointer;
        }

        button.secondary {
            background: #e8eee7;
            color: #26332a;
        }

        button.danger {
            background: #a63e3e;
        }

        button:disabled {
            opacity: 0.45;
            cursor: default;
        }

        .grid {
            display: grid;
            grid-template-columns: repeat(4, 1fr);
            gap: 7px;
        }

        .actions {
            display: grid;
            grid-template-columns: repeat(2, 1fr);
            gap: 7px;
            margin: 8px 0;
        }

        .slot {
            background: #e8eee7;
            color: #26332a;
            min-height: 65px;
            white-space: pre-line;
            overflow-wrap: anywhere;
        }

        .slot.empty {
            background: #f5f5f5;
        }

        .slot.selected {
            border: 2px solid #426449;
            background: #cfdfd0;
        }

        pre {
            white-space: pre-wrap;
            overflow-wrap: anywhere;
            font-family: inherit;
        }

        table {
            width: 100%;
            border-collapse: collapse;
            overflow-wrap: anywhere;
        }

        td, th {
            padding: 8px;
            border-bottom: 1px solid #ddd;
            text-align: left;
        }

        small {
            color: #657369;
        }

        .error {
            color: #a63e3e;
        }

        #message {
            position: sticky;
            bottom: 8px;
            background: #e8eee7;
            padding: 12px;
            border-radius: 8px;
            white-space: pre-wrap;
            overflow-wrap: anywhere;
        }
    </style>
</head>
<body>

    <h1>SpiceCarousel</h1>
    <small>Inteligentny magazyn przypraw</small>

    <section>
        <h2>Stan urządzenia</h2>

        <strong id="state">UNKNOWN</strong>

        <pre id="status">Oczekiwanie na połączenie...</pre>

        <div class="actions">
            <button class="secondary"
                    onclick="refresh()">
                Odśwież dane
            </button>

            <button data-states="IDLE"
                    onclick="deviceAction('home')">
                Bazowanie
            </button>
        </div>
    </section>

    <section>
        <h2>Magazyn przypraw</h2>

        <p>
            <small>
                Naciśnij mikrofon na klawiaturze telefonu
                i wypowiedz polecenie.
            </small>
        </p>

        <input id="voice"
                type="text"
                maxlength="150"
                autocomplete="off"
                placeholder="Podaj pieprz">

        <button onclick="voiceAction()">
            Wykonaj polecenie
        </button>

        <p>
            <small>
                Podaj pieprz<br>
                Podaj papryka słodka<br>
                Sprawdź przepis spaghetti
            </small>
        </p>
        <p id="count">0 / 16</p>

        <div class="grid" id="inventory"></div>

        <p>Wybrane miejsce:</p>

        <select id="slot"
                onchange="chooseSlot(Number(this.value))">
        </select>

        <input id="spiceName"
               maxlength="100"
               placeholder="Nazwa przyprawy">

        <div class="actions">
            <button data-states="IDLE"
                    onclick="deviceAction('select')">
                Podaj przyprawę
            </button>

            <button data-states="IDLE"
                    onclick="deviceAction('goto')">
                Ustaw miejsce
            </button>

            <button data-states="SERVICE"
                    onclick="deviceAction('add')">
                Dodaj
            </button>

            <button data-states="SERVICE"
                    onclick="deviceAction('bind')">
                Przypisz RFID
            </button>

            <button data-states="IDLE SERVICE"
                    onclick="deviceAction('rename')">
                Zmień nazwę
            </button>

            <button class="danger"
                    data-states="SERVICE"
                    onclick="deviceAction('remove')">
                Usuń
            </button>
            <button onclick="recipeAction('check')">
                Sprawdź dostępność składników
            </button>
        </div>

        <button data-states="SERVICE"
                onclick="deviceAction('done')">
            Zakończ obsługę miejsca
        </button>

        <p>
            <small>
                Przed dodaniem, usunięciem lub przypisaniem
                RFID ustaw wybrane miejsce. Po zakończeniu
                obsługi pojemnika naciśnij przycisk
                zakończenia.
            </small>
        </p>
    </section>

    <section>
        <h2>Przepisy</h2>

        <select id="recipeSelect"
                onchange="showRecipe()">
        </select>

        <input id="recipeName"
               maxlength="60"
               placeholder="Nazwa nowego przepisu">

        <div class="actions">
            <button onclick="recipeAction('add')">
                Nowy przepis
            </button>

            <button class="secondary"
                    onclick="recipeAction('rename')">
                Zmień nazwę
            </button>
        </div>

        <button class="danger"
                onclick="recipeAction('remove')">
            Usuń wybrany przepis
        </button>

        <h3>Składniki</h3>

        <table>
            <thead>
                <tr>
                    <th>Przyprawa</th>
                    <th>Ilość</th>
                    <th>Jednostka</th>
                </tr>
            </thead>
            <tbody id="ingredients"></tbody>
        </table>

        <br>

        <input id="ingredientName"
               maxlength="100"
               placeholder="Nazwa przyprawy">

        <input id="amount"
               maxlength="16"
               placeholder="Ilość, np. 1/2">

        <input id="unit"
               maxlength="24"
               placeholder="Jednostka, np. łyżeczka">

        <div class="actions">
            <button onclick="recipeAction('set')">
                Zapisz składnik
            </button>

            <button class="danger"
                    onclick="recipeAction('unset')">
                Usuń składnik
            </button>
        </div>
    </section>

    <div id="message" role="status">
        Połączono z witryną SpiceCarousel.
    </div>


<script>
    function lines(text) {
        return text.split("\n").filter(line => line !== "");
    }

    function parseInventory(text) {
        const slots = new Array(16).fill(null);

        for (const line of lines(text)) {

            const match = line.match(/^(\d+): (.*)$/);

            if (!match)
                throw new Error("Nieprawidłowy format magazynu");

            const slot = Number(match[1]);
            const value = match[2];

            if (slot < 1 || slot > 16 || slots[slot - 1])
                throw new Error("Nieprawidłowy numer miejsca");

            if (value === "PUSTE") {

                slots[slot - 1] = {
                    slot: slot,
                    name: "",
                    uid: ""
                };

            } else {

                const spice = value.match(
                    /^(.*) \[([0-9A-F]*)\]$/
                );

                if (!spice)
                    throw new Error("Nieprawidłowe dane przyprawy");

                slots[slot - 1] = {
                    slot: slot,
                    name: spice[1],
                    uid: spice[2]
                };
            }
        }

        if (slots.some(slot => slot === null))
            throw new Error("Niekompletna lista magazynu");

        return slots;
    }

   function parseRecipe(text) {
    return lines(text).map(line => {

        const fields = line.split("|");

        if (fields.length !== 3)
            throw new Error("Nieprawidłowy składnik");

        return {
            name: fields[0],
            amount: fields[1],
            unit: fields[2]
        };
    });
}

function voiceKey(text) {
    return text.toLowerCase()
        .normalize("NFD")
        .replace(/[\u0300-\u036f]/g, "")
        .replace(/ł/g, "l")
        .replace(/\s+/g, " ")
        .trim();
}

function voiceCommand(text, spices, recipes) {

    const words = voiceKey(text)
        .replace(/[.!?]+$/, "")
        .trim();

    const match = words.match(
        /^(podaj|sprawdz przepis) (.+)$/
    );

    if (!match) {
        throw new Error("Nieznane polecenie");
    }

    const pick = match[1] === "podaj";
    const names = pick ? spices : recipes;

    const found = names.filter(
        name => voiceKey(name) === match[2]
    );

    if (found.length === 0) {
        throw new Error("Nie znaleziono nazwy");
    }

    if (found.length > 1) {
        throw new Error("Niejednoznaczna nazwa");
    }

    return (pick ? "select " : "recipe check ") + found[0];
}


    function parseState(text) {
        const match = text.match(/^State: (.+)$/m);

        const allowed = [
            "IDLE",
            "WAITING_REMOVAL",
            "WAITING_RETURN",
            "SERVICE",
            "FAULT"
        ];

        return match && allowed.includes(match[1])
            ? match[1]
            : "UNKNOWN";
    }
</script>


<script>
    const $ = id => document.getElementById(id);

    let inventory = [];
    let state = "UNKNOWN";
    let busy = false;

    function message(text, error = false) {
        $("message").textContent = text;
        $("message").classList.toggle("error", error);
    }

    function updateButtons() {
        document.querySelectorAll("button").forEach(button => {

            const states = button.dataset.states;

            button.disabled = busy ||
                (states && !states.split(" ").includes(state))
                ? true
                : false;
        });

        $("recipeSelect").disabled = busy;
        $("slot").disabled = busy;
    }

    // Jedno zapytanie do ESP32 w danym momencie.
    async function run(work, silent = false) {

        if (busy) return;

        busy = true;
        updateButtons();

        try {

            await work();

        } catch (error) {

            if (!silent) {
                message(
                    error.message +
                    "\nOdśwież stan przed ponowieniem operacji.",
                    true
                );
            }

        } finally {

            busy = false;
            updateButtons();
        }
    }

    async function request(command) {

        let response;

        if (command === undefined) {

            response = await fetch("/api/status", {
                cache: "no-store"
            });

        } else {

            if (new TextEncoder().encode(command).length > 256)
                throw new Error("Polecenie jest za długie");

            response = await fetch("/api/command", {
                method: "POST",
                headers: {
                    "Content-Type": "text/plain",
                    "X-SpiceCarousel": "1"
                },
                body: command
            });
        }

        const result = await response.json();

        if (!response.ok || !result.ok)
            throw new Error(result.message || "Błąd urządzenia");

        return result;
    }

    async function refreshStatus() {

        try {

            const result = await request();

            state = parseState(result.message);

            $("status").textContent = result.message;
            $("state").textContent = state;

        } catch (error) {

            state = "UNKNOWN";

            $("state").textContent = state;
            $("status").textContent = error.message;

            throw error;
        }
    }

    // Odczyt i walidacja pola tekstowego.
    function field(id) {

        const value = $(id).value.trim();

        if (!value || /[|\x00-\x1f\x7f]/.test(value))
            throw new Error("Uzupełnij poprawnie wszystkie pola");

        return value;
    }

    function chooseSlot(number) {

        $("slot").value = String(number);

        const item = inventory[number - 1];

        $("spiceName").value = item ? item.name : "";

        document.querySelectorAll(".slot").forEach(button => {

            const selected =
                Number(button.dataset.slot) === number;

            button.classList.toggle("selected", selected);
            button.setAttribute("aria-pressed", selected);
        });
    }

    async function refreshInventory() {

        const result = await request("list");

        inventory = parseInventory(result.message);

        const grid = $("inventory");
        grid.replaceChildren();

        for (const item of inventory) {

            const button = document.createElement("button");

            button.className =
                "slot" + (item.name ? "" : " empty");

            button.dataset.slot = item.slot;

            button.textContent =
                item.slot + "\n" + (item.name || "—");

            button.title = item.uid
                ? "UID: " + item.uid
                : "Brak RFID";

            button.onclick = () => chooseSlot(item.slot);

            grid.appendChild(button);
        }

        const occupied = inventory.filter(item => item.name).length;

        $("count").textContent = occupied + " / 16 zajętych miejsc";

        chooseSlot(Number($("slot").value) || 1);
    }

    async function execute(command, reload) {

        const result = await request(command);

        message(result.message);

        try {

            await reload();

        } catch (error) {

            message(
                result.message +
                "\nNie odświeżono danych: " + error.message,
                true
            );
        }
    }
        function voiceAction() {

        run(async () => {

            const spices = inventory.map(
                item => item.name
            );

            const recipes = Array.from(
                $("recipeSelect").options,
                option => option.value
            );

            const command = voiceCommand(
                field("voice"),
                spices,
                recipes
            );

            if (command.startsWith("select ")) {

                if (state !== "IDLE") {
                    throw new Error("Karuzela nie jest gotowa");
                }

                if (!confirm(
                    "Podać przyprawę „" +
                    command.slice(7) + "”?"
                )) return;

                await execute(command, async () => {
                    await refreshStatus();
                    await refreshInventory();
                });

            } else {

                message((await request(command)).message);
            }

            $("voice").value = "";
        });
    }
    function deviceAction(action) {

        run(async () => {

            const slot = Number($("slot").value);
            const item = inventory[slot - 1];

            let command = action;

            switch (action) {

                case "home":

                    if (!confirm(
                        "Czy strefa ruchu karuzeli jest wolna?"
                    )) return;

                    break;

                case "select":

                    if (!item || !item.name)
                        throw new Error("Wybrane miejsce jest puste");

                    command = "select " + item.name;
                    break;

                case "goto":
                case "bind":

                    command = action + " " + slot;
                    break;

                case "add":
                case "rename":

                    command = action + " " + slot +
                        " " + field("spiceName");

                    break;

                case "remove":

                    if (!confirm("Usunąć przyprawę z miejsca " + slot + "?"))
                        return;

                    command = "remove " + slot;
                    break;
            }

            await execute(command, async () => {
                await refreshStatus();
                await refreshInventory();
            });
        });
    }


    async function refreshRecipeDetails() {

        const table = $("ingredients");

        table.replaceChildren();

        const name = $("recipeSelect").value;

        if (!name) return;

        const result = await request("recipe show " + name);

        const ingredients = parseRecipe(result.message);

        for (const ingredient of ingredients) {

            const row = table.insertRow();

            const nameButton = document.createElement("button");

            nameButton.className = "secondary";
            nameButton.textContent = ingredient.name;

            nameButton.onclick = () => {

                $("ingredientName").value = ingredient.name;
                $("amount").value = ingredient.amount;
                $("unit").value = ingredient.unit;
            };

            row.insertCell().appendChild(nameButton);

            row.insertCell().textContent = ingredient.amount;
            row.insertCell().textContent = ingredient.unit;
        }
    }

    async function refreshRecipes(
        preferred = $("recipeSelect").value
    ) {
        const result = await request("recipe list");

        const names = lines(result.message);

        const select = $("recipeSelect");

        select.replaceChildren();

        for (const name of names) {

            const option = document.createElement("option");

            option.value = name;
            option.textContent = name;

            select.appendChild(option);
        }

        if (names.includes(preferred))
            select.value = preferred;

        await refreshRecipeDetails();
    }

    function showRecipe() {
        run(refreshRecipeDetails);
    }

    function recipeAction(action) {

        run(async () => {

            let name = $("recipeSelect").value;
            let command;

            if (action === "add") {

                name = field("recipeName");
                command = "recipe add " + name;

            } else {

                if (!name)
                    throw new Error("Wybierz przepis");

                switch (action) {

                    case "rename":{
                        const newName = field("recipeName");

                        command = "recipe rename " +
                        name + "|" + newName;

                        name = newName;
                        break;
                    }

                    case "check":

                        message(
                            (await request(
                                "recipe check" + name
                            )).message
                        );

                    return;

                    case "remove":

                        if (!confirm("Usunąć przepis " + name + "?"))
                            return;

                        command = "recipe remove " + name;
                        break;

                    case "set":

                        command = "recipe set " +
                            name + "|" +
                            field("ingredientName") + "|" +
                            field("amount") + "|" +
                            field("unit");

                        break;

                    case "unset":

                        command = "recipe unset " +
                            name + "|" +
                            field("ingredientName");

                        break;
                }
            }

            await execute(command, async () => {
                await refreshRecipes(name);
            });
        });
    }

    function refresh() {

        run(async () => {

            await refreshStatus();
            await refreshInventory();
            await refreshRecipes();
        });
    }

    // Przygotowanie listy 16 miejsc.
    for (let i = 1; i <= 16; i++) {

        const option = document.createElement("option");

        option.value = i;
        option.textContent = "Miejsce " + i;

        $("slot").appendChild(option);
    }

    updateButtons();

    // Pierwsze pobranie danych.
    refresh();

    // Aktualizacja stanu co 2 sekundy.
    setInterval(() => {
        run(refreshStatus, true);
    }, 2000);

</script>

</body>
</html>
)SCWEB";
