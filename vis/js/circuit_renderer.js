/**
 * Quantum Circuit SVG Vector Renderer
 */
class CircuitRenderer {
    constructor(svgElementId) {
        this.svg = document.getElementById(svgElementId);
        this.wireYSpacing = 60;
        this.wireStartX = 80;
        this.gateXSpacing = 60;
        this.gateWidth = 36;
        this.gateHeight = 36;
        this.activeStep = -1;
    }

    render(circuit, activeStep = -1) {
        this.activeStep = activeStep;
        this.svg.innerHTML = ''; // Clear SVG

        const numQubits = circuit.num_qubits || 3;
        const numClbits = circuit.num_clbits || 0;
        const operations = circuit.operations || [];

        const totalGates = operations.length;
        const containerWidth = (this.svg.parentElement && this.svg.parentElement.clientWidth > 300) ? this.svg.parentElement.clientWidth : 800;
        const totalWidth = Math.max(containerWidth, this.wireStartX + (totalGates + 2) * this.gateXSpacing);
        const totalHeight = (numQubits + (numClbits > 0 ? 1 : 0)) * this.wireYSpacing + 40;

        this.svg.setAttribute('width', totalWidth);
        this.svg.setAttribute('height', totalHeight);

        // 1. Draw Qubit & Classical Wires
        for (let q = 0; q < numQubits; q++) {
            const y = this.getWireY(q);
            
            // Qubit label
            const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
            text.setAttribute('x', 20);
            text.setAttribute('y', y + 5);
            text.setAttribute('fill', '#94a3b8');
            text.setAttribute('font-family', 'Fira Code, monospace');
            text.setAttribute('font-size', '14px');
            text.setAttribute('font-weight', '600');
            text.textContent = `q[${q}]`;
            this.svg.appendChild(text);

            // Wire line
            const line = document.createElementNS('http://www.w3.org/2000/svg', 'line');
            line.setAttribute('x1', this.wireStartX);
            line.setAttribute('y1', y);
            line.setAttribute('x2', totalWidth - 40);
            line.setAttribute('y2', y);
            line.setAttribute('stroke', 'rgba(255, 255, 255, 0.2)');
            line.setAttribute('stroke-width', '2');
            this.svg.appendChild(line);
        }

        if (numClbits > 0) {
            const y = this.getWireY(numQubits);
            // Classical register label
            const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
            text.setAttribute('x', 20);
            text.setAttribute('y', y + 5);
            text.setAttribute('fill', '#64748b');
            text.setAttribute('font-family', 'Fira Code, monospace');
            text.setAttribute('font-size', '14px');
            text.textContent = `c[${numClbits}]`;
            this.svg.appendChild(text);

            // Double line for classical bus
            for (let offset of [-2, 2]) {
                const line = document.createElementNS('http://www.w3.org/2000/svg', 'line');
                line.setAttribute('x1', this.wireStartX);
                line.setAttribute('y1', y + offset);
                line.setAttribute('x2', totalWidth - 40);
                line.setAttribute('y2', y + offset);
                line.setAttribute('stroke', '#64748b');
                line.setAttribute('stroke-width', '1.5');
                this.svg.appendChild(line);
            }
        }

        // 2. Draw Active Step Marker Highlight
        if (activeStep >= 0 && activeStep <= totalGates) {
            const stepX = this.wireStartX + (activeStep + 0.5) * this.gateXSpacing;
            const stepLine = document.createElementNS('http://www.w3.org/2000/svg', 'line');
            stepLine.setAttribute('x1', stepX);
            stepLine.setAttribute('y1', 20);
            stepLine.setAttribute('x2', stepX);
            stepLine.setAttribute('y2', totalHeight - 20);
            stepLine.setAttribute('stroke', '#00f2fe');
            stepLine.setAttribute('stroke-width', '3');
            stepLine.setAttribute('stroke-dasharray', '6 4');
            this.svg.appendChild(stepLine);
        }

        // 3. Render Operations (Gates)
        operations.forEach((op, index) => {
            const x = this.wireStartX + (index + 1) * this.gateXSpacing;
            const isExecuted = activeStep < 0 || index < activeStep;

            this.renderGateOp(op, x, isExecuted);
        });
    }

    getWireY(qubitIndex) {
        return 40 + qubitIndex * this.wireYSpacing;
    }

    renderGateOp(op, x, isExecuted) {
        const type = (op.type || op.name || '').toLowerCase();
        const targets = op.targets || [];
        const controls = op.controls || [];

        const opacity = isExecuted ? '1.0' : '0.4';

        // Controlled Gates (CX, CZ, CCX, CSWAP)
        if (controls.length > 0) {
            const allQubits = [...controls, ...targets];
            const minY = this.getWireY(Math.min(...allQubits));
            const maxY = this.getWireY(Math.max(...allQubits));

            // Connector vertical wire
            const conn = document.createElementNS('http://www.w3.org/2000/svg', 'line');
            conn.setAttribute('x1', x);
            conn.setAttribute('y1', minY);
            conn.setAttribute('x2', x);
            conn.setAttribute('y2', maxY);
            conn.setAttribute('stroke', '#10b981');
            conn.setAttribute('stroke-width', '3');
            conn.setAttribute('opacity', opacity);
            this.svg.appendChild(conn);

            // Draw control dots
            controls.forEach(cQubit => {
                const cy = this.getWireY(cQubit);
                const dot = document.createElementNS('http://www.w3.org/2000/svg', 'circle');
                dot.setAttribute('cx', x);
                dot.setAttribute('cy', cy);
                dot.setAttribute('r', 6);
                dot.setAttribute('fill', '#10b981');
                dot.setAttribute('opacity', opacity);
                this.svg.appendChild(dot);
            });

            // Target XOR symbol for CX
            if (type === 'cx' || type === 'ccx') {
                const ty = this.getWireY(targets[0]);
                const outer = document.createElementNS('http://www.w3.org/2000/svg', 'circle');
                outer.setAttribute('cx', x);
                outer.setAttribute('cy', ty);
                outer.setAttribute('r', 12);
                outer.setAttribute('fill', '#12182a');
                outer.setAttribute('stroke', '#10b981');
                outer.setAttribute('stroke-width', '3');
                outer.setAttribute('opacity', opacity);
                this.svg.appendChild(outer);

                const crossH = document.createElementNS('http://www.w3.org/2000/svg', 'line');
                crossH.setAttribute('x1', x - 8); crossH.setAttribute('y1', ty);
                crossH.setAttribute('x2', x + 8); crossH.setAttribute('y2', ty);
                crossH.setAttribute('stroke', '#10b981'); crossH.setAttribute('stroke-width', '2');
                crossH.setAttribute('opacity', opacity);
                this.svg.appendChild(crossH);

                const crossV = document.createElementNS('http://www.w3.org/2000/svg', 'line');
                crossV.setAttribute('x1', x); crossV.setAttribute('y1', ty - 8);
                crossV.setAttribute('x2', x); crossV.setAttribute('y2', ty + 8);
                crossV.setAttribute('stroke', '#10b981'); crossV.setAttribute('stroke-width', '2');
                crossV.setAttribute('opacity', opacity);
                this.svg.appendChild(crossV);
                return;
            }
        }

        // SWAP Gate
        if (type === 'swap') {
            const y1 = this.getWireY(targets[0]);
            const y2 = this.getWireY(targets[1]);

            const conn = document.createElementNS('http://www.w3.org/2000/svg', 'line');
            conn.setAttribute('x1', x); conn.setAttribute('y1', y1);
            conn.setAttribute('x2', x); conn.setAttribute('y2', y2);
            conn.setAttribute('stroke', '#10b981'); conn.setAttribute('stroke-width', '3');
            conn.setAttribute('opacity', opacity);
            this.svg.appendChild(conn);

            [y1, y2].forEach(y => {
                const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
                text.setAttribute('x', x); text.setAttribute('y', y + 5);
                text.setAttribute('text-anchor', 'middle');
                text.setAttribute('fill', '#10b981');
                text.setAttribute('font-size', '18px');
                text.setAttribute('font-weight', 'bold');
                text.setAttribute('opacity', opacity);
                text.textContent = '✕';
                this.svg.appendChild(text);
            });
            return;
        }

        // Barrier
        if (type === 'barrier') {
            targets.forEach(q => {
                const y = this.getWireY(q);
                const bar = document.createElementNS('http://www.w3.org/2000/svg', 'line');
                bar.setAttribute('x1', x); bar.setAttribute('y1', y - 20);
                bar.setAttribute('x2', x); bar.setAttribute('y2', y + 20);
                bar.setAttribute('stroke', '#64748b');
                bar.setAttribute('stroke-width', '3');
                bar.setAttribute('stroke-dasharray', '4 4');
                this.svg.appendChild(bar);
            });
            return;
        }

        // Measurement Meter Gate
        if (type === 'measure') {
            const q = targets[0];
            const y = this.getWireY(q);

            const rect = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
            rect.setAttribute('x', x - 18); rect.setAttribute('y', y - 18);
            rect.setAttribute('width', 36); rect.setAttribute('height', 36);
            rect.setAttribute('rx', 6);
            rect.setAttribute('fill', '#1e293b');
            rect.setAttribute('stroke', '#f59e0b');
            rect.setAttribute('stroke-width', '2');
            rect.setAttribute('opacity', opacity);
            this.svg.appendChild(rect);

            const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
            text.setAttribute('x', x); text.setAttribute('y', y + 5);
            text.setAttribute('text-anchor', 'middle');
            text.setAttribute('fill', '#f59e0b');
            text.setAttribute('font-family', 'Fira Code, monospace');
            text.setAttribute('font-size', '14px');
            text.setAttribute('font-weight', 'bold');
            text.setAttribute('opacity', opacity);
            text.textContent = 'M';
            this.svg.appendChild(text);
            return;
        }

        // Standard Single Qubit Gate Box
        targets.forEach(q => {
            const y = this.getWireY(q);

            const gateColors = {
                'h': { fill: 'rgba(0, 242, 254, 0.15)', stroke: '#00f2fe', text: '#00f2fe' },
                'x': { fill: 'rgba(236, 72, 153, 0.15)', stroke: '#ec4899', text: '#ec4899' },
                'y': { fill: 'rgba(168, 85, 247, 0.15)', stroke: '#a855f7', text: '#a855f7' },
                'z': { fill: 'rgba(79, 172, 254, 0.15)', stroke: '#4facfe', text: '#4facfe' },
                's': { fill: 'rgba(245, 158, 11, 0.15)', stroke: '#f59e0b', text: '#f59e0b' },
                't': { fill: 'rgba(245, 158, 11, 0.15)', stroke: '#f59e0b', text: '#f59e0b' },
                'rx': { fill: 'rgba(0, 242, 254, 0.15)', stroke: '#00f2fe', text: '#00f2fe' },
                'ry': { fill: 'rgba(0, 242, 254, 0.15)', stroke: '#00f2fe', text: '#00f2fe' },
                'rz': { fill: 'rgba(0, 242, 254, 0.15)', stroke: '#00f2fe', text: '#00f2fe' }
            };

            const style = gateColors[type] || { fill: 'rgba(148, 163, 184, 0.15)', stroke: '#94a3b8', text: '#f8fafc' };

            const rect = document.createElementNS('http://www.w3.org/2000/svg', 'rect');
            rect.setAttribute('x', x - 18);
            rect.setAttribute('y', y - 18);
            rect.setAttribute('width', 36);
            rect.setAttribute('height', 36);
            rect.setAttribute('rx', 6);
            rect.setAttribute('fill', style.fill);
            rect.setAttribute('stroke', style.stroke);
            rect.setAttribute('stroke-width', '2');
            rect.setAttribute('opacity', opacity);
            this.svg.appendChild(rect);

            const text = document.createElementNS('http://www.w3.org/2000/svg', 'text');
            text.setAttribute('x', x);
            text.setAttribute('y', y + 5);
            text.setAttribute('text-anchor', 'middle');
            text.setAttribute('fill', style.text);
            text.setAttribute('font-family', 'Fira Code, monospace');
            text.setAttribute('font-size', '13px');
            text.setAttribute('font-weight', 'bold');
            text.setAttribute('opacity', opacity);
            text.textContent = type.toUpperCase();
            this.svg.appendChild(text);
        });
    }
}
