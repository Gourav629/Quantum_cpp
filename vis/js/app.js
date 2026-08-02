/**
 * Main Quantum Visualizer App Controller
 */
document.addEventListener('DOMContentLoaded', () => {
    // 1. Initial State
    let currentCircuit = {
        num_qubits: 3,
        num_clbits: 3,
        operations: []
    };

    let activeStep = -1; // -1 means end of circuit

    // 2. Initialize Components
    const renderer = new CircuitRenderer('circuitSvg');
    const blochVis = new BlochSphereVisualizer('blochCanvas');

    window.addEventListener('resize', () => {
        updateApp();
    });

    // 3. Preset Algorithms Library
    const presets = {
        bell: {
            num_qubits: 2,
            num_clbits: 2,
            operations: [
                { type: 'h', targets: [0], controls: [], params: [] },
                { type: 'cx', targets: [1], controls: [0], params: [] },
                { type: 'measure', targets: [0], controls: [], params: [] },
                { type: 'measure', targets: [1], controls: [], params: [] }
            ]
        },
        ghz: {
            num_qubits: 3,
            num_clbits: 3,
            operations: [
                { type: 'h', targets: [0], controls: [], params: [] },
                { type: 'cx', targets: [1], controls: [0], params: [] },
                { type: 'cx', targets: [2], controls: [1], params: [] },
                { type: 'measure', targets: [0], controls: [], params: [] },
                { type: 'measure', targets: [1], controls: [], params: [] },
                { type: 'measure', targets: [2], controls: [], params: [] }
            ]
        },
        grover: {
            num_qubits: 3,
            num_clbits: 3,
            operations: [
                { type: 'h', targets: [0], controls: [], params: [] },
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                // Oracle for |101> (q1=0 -> X q1)
                { type: 'x', targets: [1], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'ccx', targets: [2], controls: [0, 1], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'x', targets: [1], controls: [], params: [] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                // Diffusion Operator
                { type: 'h', targets: [0], controls: [], params: [] },
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'x', targets: [0], controls: [], params: [] },
                { type: 'x', targets: [1], controls: [], params: [] },
                { type: 'x', targets: [2], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'ccx', targets: [2], controls: [0, 1], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'x', targets: [0], controls: [], params: [] },
                { type: 'x', targets: [1], controls: [], params: [] },
                { type: 'x', targets: [2], controls: [], params: [] },
                { type: 'h', targets: [0], controls: [], params: [] },
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'measure', targets: [0], controls: [], params: [] },
                { type: 'measure', targets: [1], controls: [], params: [] },
                { type: 'measure', targets: [2], controls: [], params: [] }
            ]
        },
        qft: {
            num_qubits: 3,
            num_clbits: 3,
            operations: [
                { type: 'h', targets: [0], controls: [], params: [] },
                { type: 'cz', targets: [0], controls: [1], params: [] },
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'cz', targets: [0], controls: [2], params: [] },
                { type: 'cz', targets: [1], controls: [2], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'swap', targets: [0, 2], controls: [], params: [] }
            ]
        },
        teleport: {
            num_qubits: 3,
            num_clbits: 3,
            operations: [
                { type: 'ry', targets: [0], controls: [], params: [1.047] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'cx', targets: [2], controls: [1], params: [] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                { type: 'cx', targets: [1], controls: [0], params: [] },
                { type: 'h', targets: [0], controls: [], params: [] },
                { type: 'measure', targets: [0], controls: [], params: [] },
                { type: 'measure', targets: [1], controls: [], params: [] },
                { type: 'cx', targets: [2], controls: [1], params: [] },
                { type: 'cz', targets: [2], controls: [0], params: [] }
            ]
        },
        frqi_checkerboard: {
            num_qubits: 3,
            num_clbits: 3,
            operations: [
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                { type: 'x', targets: [1], controls: [], params: [] },
                { type: 'x', targets: [2], controls: [], params: [] },
                { type: 'ry', targets: [0], controls: [], params: [0.0] },
                { type: 'x', targets: [1], controls: [], params: [] },
                { type: 'x', targets: [2], controls: [], params: [] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                { type: 'x', targets: [2], controls: [], params: [] },
                { type: 'ry', targets: [0], controls: [], params: [1.57] },
                { type: 'x', targets: [2], controls: [], params: [] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                { type: 'x', targets: [1], controls: [], params: [] },
                { type: 'ry', targets: [0], controls: [], params: [3.14] },
                { type: 'x', targets: [1], controls: [], params: [] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                { type: 'ry', targets: [0], controls: [], params: [1.047] }
            ]
        },
        frqi_edge: {
            num_qubits: 3,
            num_clbits: 3,
            operations: [
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'ry', targets: [0], controls: [], params: [1.57] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] }
            ]
        },
        frqi_invert: {
            num_qubits: 3,
            num_clbits: 3,
            operations: [
                { type: 'h', targets: [1], controls: [], params: [] },
                { type: 'h', targets: [2], controls: [], params: [] },
                { type: 'ry', targets: [0], controls: [], params: [0.785] },
                { type: 'barrier', targets: [0, 1, 2], controls: [], params: [] },
                { type: 'x', targets: [0], controls: [], params: [] }
            ]
        }
    };

    // 4. Update UI & Run Simulation
    function updateApp() {
        const ops = currentCircuit.operations;
        const totalOps = ops.length;

        // Step bounds checking
        if (activeStep > totalOps) activeStep = totalOps;

        // Render SVG Circuit Diagram
        renderer.render(currentCircuit, activeStep);

        // Run Client-side Statevector Simulation
        const simStepLimit = activeStep < 0 ? totalOps : activeStep;
        const statevector = QuantumSimEngine.simulate(currentCircuit, simStepLimit);

        // Render State Vector & Amplitude Bars
        StateInspector.render(statevector, currentCircuit.num_qubits);

        // Render Bloch Sphere for selected qubit
        const selectedQubit = parseInt(document.getElementById('blochQubitSelect').value) || 0;
        blochVis.render(statevector, selectedQubit, currentCircuit.num_qubits);

        // Render QIP 2D Image Grid
        if (typeof QIPImageVisualizer !== 'undefined') {
            QIPImageVisualizer.render(statevector, currentCircuit.num_qubits);
        }

        // Update Info Bar & Step Indicators
        document.getElementById('valQubits').textContent = currentCircuit.num_qubits;
        document.getElementById('valGates').textContent = totalOps;
        document.getElementById('valDimension').textContent = `2^${currentCircuit.num_qubits} = ${1 << currentCircuit.num_qubits}`;

        const displayStep = activeStep < 0 ? totalOps : activeStep;
        document.getElementById('stepIndicator').textContent = `Step ${displayStep} / ${totalOps}`;

        // Update OpenQASM text box
        document.getElementById('qasmTextarea').value = exportToQasm(currentCircuit);
    }

    // 5. Gate Palette Button Handler
    document.querySelectorAll('.gate-btn').forEach(btn => {
        btn.addEventListener('click', () => {
            const gateType = btn.getAttribute('data-gate');
            addGateToCircuit(gateType);
        });
    });

    function addGateToCircuit(type) {
        const numQ = currentCircuit.num_qubits;

        if (type === 'h' || type === 'x' || type === 'y' || type === 'z' || type === 's' || type === 't' || type === 'rx' || type === 'ry' || type === 'rz') {
            currentCircuit.operations.push({ type, targets: [0], controls: [], params: [] });
        } else if (type === 'cx' || type === 'cz') {
            if (numQ >= 2) {
                currentCircuit.operations.push({ type, targets: [1], controls: [0], params: [] });
            }
        } else if (type === 'swap') {
            if (numQ >= 2) {
                currentCircuit.operations.push({ type: 'swap', targets: [0, 1], controls: [], params: [] });
            }
        } else if (type === 'ccx') {
            if (numQ >= 3) {
                currentCircuit.operations.push({ type: 'ccx', targets: [2], controls: [0, 1], params: [] });
            }
        } else if (type === 'measure') {
            currentCircuit.operations.push({ type: 'measure', targets: [0], controls: [], params: [] });
        } else if (type === 'barrier') {
            currentCircuit.operations.push({ type: 'barrier', targets: Array.from({length: numQ}, (_, i) => i), controls: [], params: [] });
        }

        activeStep = -1;
        updateApp();
    }

    // 6. Qubit Count Slider Handler
    const qubitSlider = document.getElementById('qubitSlider');
    qubitSlider.addEventListener('input', (e) => {
        const count = parseInt(e.target.value);
        currentCircuit.num_qubits = count;
        currentCircuit.num_clbits = count;
        document.getElementById('qubitCountVal').textContent = count;

        // Update Bloch qubit selector dropdown
        const select = document.getElementById('blochQubitSelect');
        select.innerHTML = '';
        for (let i = 0; i < count; i++) {
            const opt = document.createElement('option');
            opt.value = i;
            opt.textContent = `Qubit q[${i}]`;
            select.appendChild(opt);
        }

        updateApp();
    });

    // 7. Preset Selector Handler
    document.getElementById('algorithmPreset').addEventListener('change', (e) => {
        const name = e.target.value;
        if (presets[name]) {
            currentCircuit = JSON.parse(JSON.stringify(presets[name]));
            qubitSlider.value = currentCircuit.num_qubits;
            document.getElementById('qubitCountVal').textContent = currentCircuit.num_qubits;
            activeStep = -1;
            updateApp();
        }
    });

    // 8. Step Stepper Controls
    document.getElementById('btnStepReset').addEventListener('click', () => { activeStep = 0; updateApp(); });
    document.getElementById('btnStepPrev').addEventListener('click', () => {
        const maxStep = currentCircuit.operations.length;
        if (activeStep < 0) activeStep = maxStep;
        if (activeStep > 0) activeStep--;
        updateApp();
    });
    document.getElementById('btnStepNext').addEventListener('click', () => {
        const maxStep = currentCircuit.operations.length;
        if (activeStep < 0) activeStep = maxStep;
        if (activeStep < maxStep) activeStep++;
        updateApp();
    });
    document.getElementById('btnStepEnd').addEventListener('click', () => { activeStep = -1; updateApp(); });

    document.getElementById('btnClearCircuit').addEventListener('click', () => {
        currentCircuit.operations = [];
        activeStep = -1;
        updateApp();
    });

    // 9. Tab Switcher
    document.querySelectorAll('.tab-btn').forEach(btn => {
        btn.addEventListener('click', () => {
            document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('active'));
            document.querySelectorAll('.tab-content').forEach(c => c.classList.remove('active'));
            btn.classList.add('active');
            document.getElementById(btn.getAttribute('data-tab')).classList.add('active');
        });
    });

    document.getElementById('blochQubitSelect').addEventListener('change', () => { updateApp(); });

    // 10. OpenQASM Exporter & Parser Functions
    function exportToQasm(circuit) {
        let qasm = `OPENQASM 2.0;\ninclude "qelib1.inc";\n\nqreg q[${circuit.num_qubits}];\ncreg c[${circuit.num_clbits}];\n\n`;
        circuit.operations.forEach(op => {
            const t = (op.type || op.name).toLowerCase();
            if (t === 'cx') qasm += `cx q[${op.controls[0]}], q[${op.targets[0]}];\n`;
            else if (t === 'cz') qasm += `cz q[${op.controls[0]}], q[${op.targets[0]}];\n`;
            else if (t === 'swap') qasm += `swap q[${op.targets[0]}], q[${op.targets[1]}];\n`;
            else if (t === 'ccx') qasm += `ccx q[${op.controls[0]}], q[${op.controls[1]}], q[${op.targets[0]}];\n`;
            else if (t === 'measure') qasm += `measure q[${op.targets[0]}] -> c[${op.targets[0]}];\n`;
            else if (t === 'barrier') qasm += `barrier q;\n`;
            else qasm += `${t} q[${op.targets[0]}];\n`;
        });
        return qasm;
    }

    function parseQasmToCircuit(qasmStr) {
        const lines = qasmStr.split('\n');
        let numQubits = 3;
        let numClbits = 3;
        const operations = [];

        lines.forEach(line => {
            const l = line.trim();
            if (l.startsWith('qreg')) {
                const match = l.match(/\[(\d+)\]/);
                if (match) numQubits = parseInt(match[1]);
            } else if (l.startsWith('creg')) {
                const match = l.match(/\[(\d+)\]/);
                if (match) numClbits = parseInt(match[1]);
            } else if (l.startsWith('h q[')) {
                const q = parseInt(l.match(/q\[(\d+)\]/)[1]);
                operations.push({ type: 'h', targets: [q], controls: [], params: [] });
            } else if (l.startsWith('x q[')) {
                const q = parseInt(l.match(/q\[(\d+)\]/)[1]);
                operations.push({ type: 'x', targets: [q], controls: [], params: [] });
            } else if (l.startsWith('y q[')) {
                const q = parseInt(l.match(/q\[(\d+)\]/)[1]);
                operations.push({ type: 'y', targets: [q], controls: [], params: [] });
            } else if (l.startsWith('z q[')) {
                const q = parseInt(l.match(/q\[(\d+)\]/)[1]);
                operations.push({ type: 'z', targets: [q], controls: [], params: [] });
            } else if (l.startsWith('s q[')) {
                const q = parseInt(l.match(/q\[(\d+)\]/)[1]);
                operations.push({ type: 's', targets: [q], controls: [], params: [] });
            } else if (l.startsWith('t q[')) {
                const q = parseInt(l.match(/q\[(\d+)\]/)[1]);
                operations.push({ type: 't', targets: [q], controls: [], params: [] });
            } else if (l.startsWith('cx q[')) {
                const matches = [...l.matchAll(/q\[(\d+)\]/g)];
                if (matches.length >= 2) {
                    const c = parseInt(matches[0][1]);
                    const t = parseInt(matches[1][1]);
                    operations.push({ type: 'cx', targets: [t], controls: [c], params: [] });
                }
            } else if (l.startsWith('cz q[')) {
                const matches = [...l.matchAll(/q\[(\d+)\]/g)];
                if (matches.length >= 2) {
                    const c = parseInt(matches[0][1]);
                    const t = parseInt(matches[1][1]);
                    operations.push({ type: 'cz', targets: [t], controls: [c], params: [] });
                }
            } else if (l.startsWith('swap q[')) {
                const matches = [...l.matchAll(/q\[(\d+)\]/g)];
                if (matches.length >= 2) {
                    const q1 = parseInt(matches[0][1]);
                    const q2 = parseInt(matches[1][1]);
                    operations.push({ type: 'swap', targets: [q1, q2], controls: [], params: [] });
                }
            } else if (l.startsWith('ccx q[')) {
                const matches = [...l.matchAll(/q\[(\d+)\]/g)];
                if (matches.length >= 3) {
                    const c1 = parseInt(matches[0][1]);
                    const c2 = parseInt(matches[1][1]);
                    const t = parseInt(matches[2][1]);
                    operations.push({ type: 'ccx', targets: [t], controls: [c1, c2], params: [] });
                }
            } else if (l.startsWith('measure q[')) {
                const match = l.match(/q\[(\d+)\]/);
                if (match) {
                    const q = parseInt(match[1]);
                    operations.push({ type: 'measure', targets: [q], controls: [], params: [] });
                }
            } else if (l.startsWith('barrier')) {
                operations.push({ type: 'barrier', targets: Array.from({length: numQubits}, (_, i) => i), controls: [], params: [] });
            }
        });

        return { num_qubits: numQubits, num_clbits: numClbits, operations };
    }

    // 11. Run Simulation & Shot Sampling Controls
    function runFullSimulation() {
        const statevector = QuantumSimEngine.simulate(currentCircuit);
        const shotCount = parseInt(document.getElementById('shotCountSelect').value) || 1024;
        const counts = QuantumSimEngine.sampleShots(statevector, currentCircuit.num_qubits, shotCount);
        StateInspector.renderShotHistogram(counts, shotCount);
        alert(`Quantum Simulation executed successfully across ${shotCount} Monte Carlo measurement shots!`);
    }

    document.getElementById('btnRunSimulation').addEventListener('click', () => {
        runFullSimulation();
        // Switch to shots tab
        document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('active'));
        document.querySelectorAll('.tab-content').forEach(c => c.classList.remove('active'));
        const shotsTabBtn = document.querySelector('[data-tab="shotsTab"]');
        if (shotsTabBtn) shotsTabBtn.classList.add('active');
        const shotsTabContent = document.getElementById('shotsTab');
        if (shotsTabContent) shotsTabContent.classList.add('active');
    });

    document.getElementById('btnExecuteShots').addEventListener('click', () => {
        runFullSimulation();
    });

    document.getElementById('btnApplyQasm').addEventListener('click', () => {
        const code = document.getElementById('qasmTextarea').value;
        try {
            currentCircuit = parseQasmToCircuit(code);
            qubitSlider.value = currentCircuit.num_qubits;
            document.getElementById('qubitCountVal').textContent = currentCircuit.num_qubits;
            activeStep = -1;
            updateApp();
            alert('OpenQASM code compiled and loaded into quantum circuit engine!');
        } catch (e) {
            alert('Error parsing OpenQASM: ' + e.message);
        }
    });

    // 12. Modal Import & Export Handlers
    const modal = document.getElementById('importModal');
    document.getElementById('btnImport').addEventListener('click', () => { modal.classList.add('active'); });
    document.getElementById('btnCloseModal').addEventListener('click', () => { modal.classList.remove('active'); });

    document.getElementById('btnExportQasm').addEventListener('click', () => {
        const text = exportToQasm(currentCircuit);
        navigator.clipboard.writeText(text);
        alert('OpenQASM code copied to clipboard!');
    });

    document.getElementById('btnExportJson').addEventListener('click', () => {
        const text = JSON.stringify(currentCircuit, null, 2);
        navigator.clipboard.writeText(text);
        alert('JSON circuit layout copied to clipboard!');
    });

    document.getElementById('btnExecuteImport').addEventListener('click', () => {
        const input = document.getElementById('importTextarea').value;
        try {
            if (input.trim().startsWith('{')) {
                currentCircuit = JSON.parse(input);
            } else {
                currentCircuit = parseQasmToCircuit(input);
            }
            qubitSlider.value = currentCircuit.num_qubits;
            modal.classList.remove('active');
            updateApp();
        } catch (e) {
            alert('Failed to parse input: ' + e.message);
        }
    });

    // Initial load preset: Bell State
    currentCircuit = JSON.parse(JSON.stringify(presets.bell));
    qubitSlider.value = currentCircuit.num_qubits;
    updateApp();
});
