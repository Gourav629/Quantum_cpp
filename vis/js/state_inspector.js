/**
 * Quantum State Inspector & Client-side Quantum Simulator Engine
 */
class QuantumSimEngine {
    static getIdentityMatrix(n) {
        let m = [];
        for (let i = 0; i < n; i++) {
            m[i] = [];
            for (let j = 0; j < n; j++) {
                m[i][j] = (i === j) ? { re: 1, im: 0 } : { re: 0, im: 0 };
            }
        }
        return m;
    }

    static simulate(circuit, stepLimit = -1) {
        const numQubits = circuit.num_qubits || 3;
        const dim = 1 << numQubits;

        let state = new Array(dim).fill(0).map((_, i) => (i === 0 ? { re: 1.0, im: 0.0 } : { re: 0.0, im: 0.0 }));

        const ops = circuit.operations || [];
        const limit = (stepLimit >= 0 && stepLimit <= ops.length) ? stepLimit : ops.length;

        for (let i = 0; i < limit; i++) {
            const op = ops[i];
            const type = (op.type || op.name || '').toLowerCase();
            const targets = op.targets || [];
            const controls = op.controls || [];

            if (type === 'h') {
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: 1/Math.SQRT2, im: 0 }, { re: 1/Math.SQRT2, im: 0 }],
                    [{ re: 1/Math.SQRT2, im: 0 }, { re: -1/Math.SQRT2, im: 0 }]
                ]);
            } else if (type === 'x') {
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: 0, im: 0 }, { re: 1, im: 0 }],
                    [{ re: 1, im: 0 }, { re: 0, im: 0 }]
                ]);
            } else if (type === 'y') {
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: 0, im: 0 }, { re: 0, im: -1 }],
                    [{ re: 0, im: 1 }, { re: 0, im: 0 }]
                ]);
            } else if (type === 'z') {
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: 1, im: 0 }, { re: 0, im: 0 }],
                    [{ re: 0, im: 0 }, { re: -1, im: 0 }]
                ]);
            } else if (type === 's') {
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: 1, im: 0 }, { re: 0, im: 0 }],
                    [{ re: 0, im: 0 }, { re: 0, im: 1 }]
                ]);
            } else if (type === 't') {
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: 1, im: 0 }, { re: 0, im: 0 }],
                    [{ re: 0, im: 0 }, { re: 1/Math.SQRT2, im: 1/Math.SQRT2 }]
                ]);
            } else if (type === 'rx') {
                const theta = (op.params && op.params[0]) || Math.PI / 2;
                const c = Math.cos(theta / 2);
                const s = Math.sin(theta / 2);
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: c, im: 0 }, { re: 0, im: -s }],
                    [{ re: 0, im: -s }, { re: c, im: 0 }]
                ]);
            } else if (type === 'ry') {
                const theta = (op.params && op.params[0]) || Math.PI / 2;
                const c = Math.cos(theta / 2);
                const s = Math.sin(theta / 2);
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: c, im: 0 }, { re: -s, im: 0 }],
                    [{ re: s, im: 0 }, { re: c, im: 0 }]
                ]);
            } else if (type === 'rz') {
                const theta = (op.params && op.params[0]) || Math.PI / 2;
                const ht = theta / 2;
                this.applySingleGate(state, numQubits, targets[0], [
                    [{ re: Math.cos(-ht), im: Math.sin(-ht) }, { re: 0, im: 0 }],
                    [{ re: 0, im: 0 }, { re: Math.cos(ht), im: Math.sin(ht) }]
                ]);
            } else if (type === 'cx') {
                this.applyControlledGate(state, numQubits, controls[0], targets[0], [
                    [{ re: 0, im: 0 }, { re: 1, im: 0 }],
                    [{ re: 1, im: 0 }, { re: 0, im: 0 }]
                ]);
            } else if (type === 'cz') {
                this.applyControlledGate(state, numQubits, controls[0], targets[0], [
                    [{ re: 1, im: 0 }, { re: 0, im: 0 }],
                    [{ re: 0, im: 0 }, { re: -1, im: 0 }]
                ]);
            } else if (type === 'swap') {
                this.applySwapGate(state, numQubits, targets[0], targets[1]);
            } else if (type === 'ccx') {
                this.applyMultiControlledGate(state, numQubits, controls, targets[0], [
                    [{ re: 0, im: 0 }, { re: 1, im: 0 }],
                    [{ re: 1, im: 0 }, { re: 0, im: 0 }]
                ]);
            }
        }

        return state;
    }

    static applySingleGate(state, numQubits, target, mat) {
        const mask = 1 << target;
        const dim = 1 << numQubits;

        for (let i = 0; i < dim; i++) {
            if ((i & mask) === 0) {
                const i0 = i;
                const i1 = i | mask;

                const v0 = state[i0];
                const v1 = state[i1];

                // v0' = u00*v0 + u01*v1
                state[i0] = {
                    re: mat[0][0].re * v0.re - mat[0][0].im * v0.im + mat[0][1].re * v1.re - mat[0][1].im * v1.im,
                    im: mat[0][0].re * v0.im + mat[0][0].im * v0.re + mat[0][1].re * v1.im + mat[0][1].im * v1.re
                };
                // v1' = u10*v0 + u11*v1
                state[i1] = {
                    re: mat[1][0].re * v0.re - mat[1][0].im * v0.im + mat[1][1].re * v1.re - mat[1][1].im * v1.im,
                    im: mat[1][0].re * v0.im + mat[1][0].im * v0.re + mat[1][1].re * v1.im + mat[1][1].im * v1.re
                };
            }
        }
    }

    static applyControlledGate(state, numQubits, control, target, mat) {
        const ctrlMask = 1 << control;
        const tgtMask = 1 << target;
        const dim = 1 << numQubits;

        for (let i = 0; i < dim; i++) {
            if ((i & ctrlMask) !== 0 && (i & tgtMask) === 0) {
                const i0 = i;
                const i1 = i | tgtMask;

                const v0 = state[i0];
                const v1 = state[i1];

                state[i0] = {
                    re: mat[0][0].re * v0.re - mat[0][0].im * v0.im + mat[0][1].re * v1.re - mat[0][1].im * v1.im,
                    im: mat[0][0].re * v0.im + mat[0][0].im * v0.re + mat[0][1].re * v1.im + mat[0][1].im * v1.re
                };
                state[i1] = {
                    re: mat[1][0].re * v0.re - mat[1][0].im * v0.im + mat[1][1].re * v1.re - mat[1][1].im * v1.im,
                    im: mat[1][0].re * v0.im + mat[1][0].im * v0.re + mat[1][1].re * v1.im + mat[1][1].im * v1.re
                };
            }
        }
    }

    static applyMultiControlledGate(state, numQubits, controls, target, mat) {
        let ctrlCombinedMask = 0;
        controls.forEach(c => ctrlCombinedMask |= (1 << c));
        const tgtMask = 1 << target;
        const dim = 1 << numQubits;

        for (let i = 0; i < dim; i++) {
            if ((i & ctrlCombinedMask) === ctrlCombinedMask && (i & tgtMask) === 0) {
                const i0 = i;
                const i1 = i | tgtMask;

                const v0 = state[i0];
                const v1 = state[i1];

                state[i0] = {
                    re: mat[0][0].re * v0.re - mat[0][0].im * v0.im + mat[0][1].re * v1.re - mat[0][1].im * v1.im,
                    im: mat[0][0].re * v0.im + mat[0][0].im * v0.re + mat[0][1].re * v1.im + mat[0][1].im * v1.re
                };
                state[i1] = {
                    re: mat[1][0].re * v0.re - mat[1][0].im * v0.im + mat[1][1].re * v1.re - mat[1][1].im * v1.im,
                    im: mat[1][0].re * v0.im + mat[1][0].im * v0.re + mat[1][1].re * v1.im + mat[1][1].im * v1.re
                };
            }
        }
    }

    static applySwapGate(state, numQubits, q1, q2) {
        const mask1 = 1 << q1;
        const mask2 = 1 << q2;
        const dim = 1 << numQubits;

        for (let i = 0; i < dim; i++) {
            const b1 = (i & mask1) ? 1 : 0;
            const b2 = (i & mask2) ? 1 : 0;
            if (b1 !== b2 && b1 === 0) {
                const j = i ^ (mask1 | mask2);
                const temp = state[i];
                state[i] = state[j];
                state[j] = temp;
            }
        }
    }
    static sampleShots(statevector, numQubits, shots = 1024) {
        const dim = 1 << numQubits;
        const probs = new Array(dim);
        for (let i = 0; i < dim; i++) {
            const c = statevector[i] || { re: 0, im: 0 };
            probs[i] = c.re * c.re + c.im * c.im;
        }

        // Cumulative distribution array for random sampling
        const cdf = new Array(dim);
        let cum = 0;
        for (let i = 0; i < dim; i++) {
            cum += probs[i];
            cdf[i] = cum;
        }

        const counts = {};
        for (let s = 0; s < shots; s++) {
            const r = Math.random() * (cum || 1);
            let idx = 0;
            while (idx < dim - 1 && r > cdf[idx]) {
                idx++;
            }
            const bitstring = idx.toString(2).padStart(numQubits, '0');
            counts[bitstring] = (counts[bitstring] || 0) + 1;
        }

        return counts;
    }
}

/**
 * State Inspector UI Manager
 */
class StateInspector {
    static render(statevector, numQubits) {
        const diracEl = document.getElementById('diracStateDisplay');
        const barsEl = document.getElementById('amplitudeBars');

        if (!diracEl || !barsEl) return;

        let diracTerms = [];
        barsEl.innerHTML = '';

        const dim = 1 << numQubits;

        for (let i = 0; i < dim; i++) {
            const c = statevector[i] || { re: 0, im: 0 };
            const prob = c.re * c.re + c.im * c.im;

            const binaryStr = i.toString(2).padStart(numQubits, '0');

            // Format Dirac notation
            if (prob > 0.001) {
                let coefStr = '';
                const mag = Math.sqrt(prob);
                if (Math.abs(mag - 1.0) < 0.01) coefStr = '';
                else if (Math.abs(mag - 1 / Math.SQRT2) < 0.01) coefStr = '1/√2 ';
                else coefStr = `${mag.toFixed(3)} `;

                diracTerms.push(`${coefStr}|${binaryStr}⟩`);
            }

            // Create amplitude bar row
            const row = document.createElement('div');
            row.className = 'bar-row';

            const pct = (prob * 100).toFixed(1);

            row.innerHTML = `
                <div class="bar-label">|${binaryStr}⟩</div>
                <div class="bar-track">
                    <div class="bar-fill" style="width: ${pct}%"></div>
                </div>
                <div class="bar-value">${pct}%</div>
            `;
            barsEl.appendChild(row);
        }

        if (diracTerms.length === 0) {
            diracEl.textContent = '|Ψ⟩ = |0⟩';
        } else {
            diracEl.textContent = `|Ψ⟩ = ${diracTerms.join(' + ')}`;
        }
    }

    static renderShotHistogram(counts, totalShots) {
        const container = document.getElementById('shotHistogramBars');
        if (!container) return;
        container.innerHTML = '';

        Object.keys(counts).sort().forEach(bitstring => {
            const count = counts[bitstring];
            const pct = ((count / totalShots) * 100).toFixed(1);

            const row = document.createElement('div');
            row.className = 'bar-row';
            row.innerHTML = `
                <div class="bar-label">|${bitstring}⟩</div>
                <div class="bar-track">
                    <div class="bar-fill" style="width: ${pct}%; background: linear-gradient(90deg, #10b981, #00f2fe);"></div>
                </div>
                <div class="bar-value">${count} (${pct}%)</div>
            `;
            container.appendChild(row);
        });
    }
}

/**
 * Quantum Image Processing (QIP) 2D Grid Visualizer
 */
class QIPImageVisualizer {
    static render(statevector, numQubits) {
        const canvas = document.getElementById('qipImageCanvas');
        const matrixEl = document.getElementById('qipPixelMatrix');
        if (!canvas || !matrixEl) return;

        const ctx = canvas.getContext('2d');
        ctx.clearRect(0, 0, canvas.width, canvas.height);

        // Assume FRQI encoding: color qubit = 0, position qubits = 1..(numQubits-1)
        const posQubits = Math.max(1, numQubits - 1);
        const numPixels = 1 << posQubits;
        const gridSize = Math.ceil(Math.sqrt(numPixels));

        const pixelSize = canvas.width / gridSize;
        matrixEl.innerHTML = '';

        let matrixHTML = '<table class="qip-table" style="width:100%; border-collapse:collapse; margin-top:10px; font-family:var(--font-code); font-size:11px; text-align:center;">';

        for (let row = 0; row < gridSize; row++) {
            matrixHTML += '<tr>';
            for (let col = 0; col < gridSize; col++) {
                const pixelIdx = row * gridSize + col;

                let grayInt = 0;
                if (pixelIdx < numPixels) {
                    const idx0 = pixelIdx << 1;       // Color qubit = 0
                    const idx1 = (pixelIdx << 1) | 1; // Color qubit = 1

                    const c0 = statevector[idx0] || { re: 0, im: 0 };
                    const c1 = statevector[idx1] || { re: 0, im: 0 };

                    const p0 = c0.re * c0.re + c0.im * c0.im;
                    const p1 = c1.re * c1.re + c1.im * c1.im;

                    const norm = p0 + p1;
                    const ratio = norm > 0.0001 ? (p1 / norm) : 0.0;
                    grayInt = Math.round(ratio * 255);
                }

                // Draw pixel cell on Canvas
                ctx.fillStyle = `rgb(${grayInt}, ${grayInt}, ${grayInt})`;
                ctx.fillRect(col * pixelSize, row * pixelSize, pixelSize, pixelSize);

                // Cell border outline
                ctx.strokeStyle = 'rgba(0, 242, 254, 0.4)';
                ctx.lineWidth = 1;
                ctx.strokeRect(col * pixelSize, row * pixelSize, pixelSize, pixelSize);

                matrixHTML += `<td style="padding:4px; border:1px solid rgba(255,255,255,0.1); background:rgba(${grayInt},${grayInt},${grayInt},0.2);">(${row},${col})<br><strong style="color:var(--accent-cyan);">${grayInt}</strong></td>`;
            }
            matrixHTML += '</tr>';
        }
        matrixHTML += '</table>';
        matrixEl.innerHTML = matrixHTML;
    }
}
