
// ==========================================
// SMART CONNECTED VEHICLE CLUSTER
// Milestone 1: Dashboard simulation
// ==========================================

// 1. Initial simulated vehicle data
const vehicle = {
    battery: 82,
    fuel: 64,
    bleConnected: true,
    navigation: {
        instruction: "Turn left",
        distance: 100,
        destination: "City Centre",
        direction: "left"
    }
};

// 2. Get HTML elements
const batteryValue = document.getElementById("batteryValue");
const fuelValue = document.getElementById("fuelValue");

const batteryGauge = document.getElementById("batteryGauge");
const fuelGauge = document.getElementById("fuelGauge");

const batteryStatus = document.getElementById("batteryStatus");
const fuelStatus = document.getElementById("fuelStatus");

const batteryCaption = document.getElementById("batteryCaption");
const fuelCaption = document.getElementById("fuelCaption");

const batterySlider = document.getElementById("batterySlider");
const fuelSlider = document.getElementById("fuelSlider");

const batterySliderValue =
    document.getElementById("batterySliderValue");

const fuelSliderValue =
    document.getElementById("fuelSliderValue");

const bleDot = document.getElementById("bleDot");
const bleText = document.getElementById("bleText");
const bleToggle = document.getElementById("bleToggle");

const alertList = document.getElementById("alertList");
const alertCount = document.getElementById("alertCount");

// 3. Update battery display
function updateBattery(value) {
    vehicle.battery = Number(value);

    batteryValue.textContent = vehicle.battery;
    batterySlider.value = vehicle.battery;
    batterySliderValue.textContent = vehicle.battery + "%";

    batteryGauge.style.setProperty(
        "--level",
        (vehicle.battery * 0.75) + "%"
    );

    if (vehicle.battery <= 20) {
        batteryGauge.style.setProperty(
            "--gauge-color",
            "var(--danger)"
        );
        batteryStatus.textContent = "LOW";
        batteryStatus.style.color = "var(--danger)";
        batteryCaption.textContent = "LOW BATTERY WARNING";
    } else if (vehicle.battery <= 40) {
        batteryGauge.style.setProperty(
            "--gauge-color",
            "var(--warning)"
        );
        batteryStatus.textContent = "MODERATE";
        batteryStatus.style.color = "var(--warning)";
        batteryCaption.textContent = "BATTERY LEVEL MODERATE";
    } else {
        batteryGauge.style.setProperty(
            "--gauge-color",
            "var(--cyan)"
        );
        batteryStatus.textContent = "NORMAL";
        batteryStatus.style.color = "#55e6a5";
        batteryCaption.textContent = "OPTIMAL VOLTAGE";
    }

    updateAlerts();
}

// 4. Update fuel display
function updateFuel(value) {
    vehicle.fuel = Number(value);

    fuelValue.textContent = vehicle.fuel;
    fuelSlider.value = vehicle.fuel;
    fuelSliderValue.textContent = vehicle.fuel + "%";

    fuelGauge.style.setProperty(
        "--level",
        (vehicle.fuel * 0.75) + "%"
    );

    if (vehicle.fuel <= 15) {
        fuelGauge.style.setProperty(
            "--gauge-color",
            "var(--danger)"
        );
        fuelStatus.textContent = "CRITICAL";
        fuelStatus.style.color = "var(--danger)";
        fuelCaption.textContent = "REFUEL IMMEDIATELY";
    } else if (vehicle.fuel <= 30) {
        fuelGauge.style.setProperty(
            "--gauge-color",
            "var(--warning)"
        );
        fuelStatus.textContent = "LOW";
        fuelStatus.style.color = "var(--warning)";
        fuelCaption.textContent = "FUEL LEVEL LOW";
    } else {
        fuelGauge.style.setProperty(
            "--gauge-color",
            "var(--cyan)"
        );
        fuelStatus.textContent = "NORMAL";
        fuelStatus.style.color = "#55e6a5";
        fuelCaption.textContent = "FUEL AVAILABLE";
    }

    updateAlerts();
}

// 5. Generate vehicle alerts
function updateAlerts() {
    const alerts = [];

    if (vehicle.battery <= 20) {
        alerts.push({
            message: "Battery level critically low",
            type: "danger"
        });
    } else if (vehicle.battery <= 40) {
        alerts.push({
            message: "Battery level is getting low",
            type: "warning"
        });
    }

    if (vehicle.fuel <= 15) {
        alerts.push({
            message: "Fuel critically low — refuel now",
            type: "danger"
        });
    } else if (vehicle.fuel <= 30) {
        alerts.push({
            message: "Fuel level is low",
            type: "warning"
        });
    }

    if (!vehicle.bleConnected) {
        alerts.push({
            message: "Smartphone BLE disconnected",
            type: "warning"
        });
    }

    alertCount.textContent = alerts.length;

    if (alerts.length === 0) {
        alertList.innerHTML =
            '<div class="no-alert">✓ All systems operating normally</div>';
        return;
    }

    alertList.innerHTML = alerts.map(alert => {
        return `<div class="alert-item ${alert.type}">
                    ⚠ ${alert.message}
                </div>`;
    }).join("");
}

// 6. Update BLE connection status (simulation only)
function updateBLE() {
    bleText.textContent =
        vehicle.bleConnected ? "CONNECTED" : "DISCONNECTED";

    bleDot.classList.toggle(
        "disconnected",
        !vehicle.bleConnected
    );

    bleToggle.textContent =
        vehicle.bleConnected ? "Disconnect BLE" : "Connect BLE";

    updateAlerts();
}

// 7. Update navigation instruction
function updateNavigation(instruction, direction, distance) {
    vehicle.navigation.instruction = instruction;
    vehicle.navigation.direction = direction;
    vehicle.navigation.distance = distance;

    document.getElementById("navInstruction").textContent =
        instruction;

    document.getElementById("turnIcon").textContent =
        direction === "left" ? "↰" :
        direction === "right" ? "↱" : "↑";

    document.getElementById("navDistance").textContent =
        distance + " m ahead";
}

// 8. Battery and fuel slider events
batterySlider.addEventListener("input", function () {
    updateBattery(this.value);
});

fuelSlider.addEventListener("input", function () {
    updateFuel(this.value);
});

// 9. BLE toggle button
bleToggle.addEventListener("click", function () {
    vehicle.bleConnected = !vehicle.bleConnected;
    updateBLE();
});

// 10. Navigation test buttons
document.getElementById("leftTurn").addEventListener("click", () => {
    updateNavigation("Turn left", "left", 100);
});

document.getElementById("rightTurn").addEventListener("click", () => {
    updateNavigation("Turn right", "right", 250);
});

document.getElementById("straight").addEventListener("click", () => {
    updateNavigation("Continue straight", "straight", 500);
});

document.getElementById("nextDistance").addEventListener("click", () => {
    const distances = [50, 100, 200, 300, 500, 800];

    const randomDistance =
        distances[Math.floor(Math.random() * distances.length)];

    document.getElementById("navDistance").textContent =
        randomDistance + " m ahead";
});

// 11. Destination display
document.getElementById("destination").textContent =
    vehicle.navigation.destination;

// 12. Digital clock
function updateClock() {
    const now = new Date();

    document.getElementById("clock").textContent =
        now.toLocaleTimeString("en-IN", {
            hour: "2-digit",
            minute: "2-digit",
            hour12: false
        });
}

// 13. Initialize dashboard
function initializeDashboard() {
    updateBattery(vehicle.battery);
    updateFuel(vehicle.fuel);
    updateBLE();
    updateClock();

    setInterval(updateClock, 1000);
}

initializeDashboard();
