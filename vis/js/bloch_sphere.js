/**
 * Interactive Bloch Sphere Visualizer
 */
class BlochSphereVisualizer {
    constructor(canvasId) {
        this.canvas = document.getElementById(canvasId);
        this.ctx = this.canvas.getContext('2d');
        this.radius = 110;
        this.centerX = this.canvas.width / 2;
        this.centerY = this.canvas.height / 2;
    }

    render(statevector, targetQubit = 0, numQubits = 1) {
        this.centerX = this.canvas.width / 2;
        this.centerY = this.canvas.height / 2;
        this.ctx.clearRect(0, 0, this.canvas.width, this.canvas.height);

        // 1. Calculate reduced density matrix / state parameters for targetQubit
        const { x, y, z, theta, phi } = this.calculateBlochVector(statevector, targetQubit, numQubits);

        // 2. Draw Sphere Outlines & Grid Lines
        this.drawSphereOutline();

        // 3. Draw Axes (X, Y, Z)
        this.drawAxes();

        // 4. Draw State Vector Arrow
        this.drawVectorArrow(x, y, z);

        // 5. Update Coordinate Text
        const coordsEl = document.getElementById('blochCoords');
        if (coordsEl) {
            coordsEl.innerHTML = 
                `θ = ${theta.toFixed(2)}° | φ = ${phi.toFixed(2)}°<br>` +
                `⟨X⟩ = ${x.toFixed(2)} | ⟨Y⟩ = ${y.toFixed(2)} | ⟨Z⟩ = ${z.toFixed(2)}`;
        }
    }

    calculateBlochVector(statevector, targetQubit, numQubits) {
        let x = 0.0, y = 0.0, z = 1.0;

        if (!statevector || statevector.length === 0) {
            return { x, y, z, theta: 0, phi: 0 };
        }

        // Trace out other qubits to compute expectation values <X>, <Y>, <Z> for targetQubit
        const dim = 1 << numQubits;
        const mask = 1 << targetQubit;

        let expX = 0.0, expY = 0.0, expZ = 0.0;

        for (let i = 0; i < dim; i++) {
            if ((i & mask) === 0) {
                const i0 = i;
                const i1 = i | mask;

                const c0 = statevector[i0] || { re: 0, im: 0 };
                const c1 = statevector[i1] || { re: 0, im: 0 };

                // c0 = a + bi, c1 = c + di
                // <Z> = |c0|^2 - |c1|^2
                const p0 = c0.re * c0.re + c0.im * c0.im;
                const p1 = c1.re * c1.re + c1.im * c1.im;
                expZ += (p0 - p1);

                // <X> = 2 * Re(c0 * c1*) = 2 * (a*c + b*d)
                expX += 2.0 * (c0.re * c1.re + c0.im * c1.im);

                // <Y> = 2 * Im(c0* * c1) = 2 * (a*d - b*c)
                expY += 2.0 * (c0.re * c1.im - c0.im * c1.re);
            }
        }

        x = expX;
        y = expY;
        z = expZ;

        // Compute theta and phi in degrees
        const norm = Math.sqrt(x*x + y*y + z*z);
        let theta = Math.acos(Math.max(-1, Math.min(1, z / (norm || 1)))) * (180 / Math.PI);
        let phi = Math.atan2(y, x) * (180 / Math.PI);
        if (phi < 0) phi += 360;

        return { x, y, z, theta, phi };
    }

    drawSphereOutline() {
        const ctx = this.ctx;
        ctx.save();

        // Main outer sphere circle
        ctx.beginPath();
        ctx.arc(this.centerX, this.centerY, this.radius, 0, 2 * Math.PI);
        ctx.strokeStyle = 'rgba(0, 242, 254, 0.4)';
        ctx.lineWidth = 2;
        ctx.shadowColor = 'rgba(0, 242, 254, 0.3)';
        ctx.shadowBlur = 10;
        ctx.stroke();

        // Equatorial ellipse
        ctx.beginPath();
        ctx.ellipse(this.centerX, this.centerY, this.radius, this.radius * 0.3, 0, 0, 2 * Math.PI);
        ctx.strokeStyle = 'rgba(255, 255, 255, 0.15)';
        ctx.lineWidth = 1.5;
        ctx.setLineDash([4, 4]);
        ctx.stroke();

        ctx.restore();
    }

    drawAxes() {
        const ctx = this.ctx;
        ctx.save();
        ctx.font = '12px Fira Code, monospace';

        // Z-axis (Vertical: |0> top, |1> bottom)
        ctx.beginPath();
        ctx.moveTo(this.centerX, this.centerY - this.radius - 15);
        ctx.lineTo(this.centerX, this.centerY + this.radius + 15);
        ctx.strokeStyle = 'rgba(255, 255, 255, 0.3)';
        ctx.lineWidth = 1.5;
        ctx.stroke();

        ctx.fillStyle = '#00f2fe';
        ctx.fillText('|0⟩ (+Z)', this.centerX - 24, this.centerY - this.radius - 20);
        ctx.fillText('|1⟩ (-Z)', this.centerX - 24, this.centerY + this.radius + 30);

        // X-axis (Diagonal forward-left)
        const xLenX = -this.radius * 0.7;
        const xLenY = this.radius * 0.4;
        ctx.beginPath();
        ctx.moveTo(this.centerX, this.centerY);
        ctx.lineTo(this.centerX + xLenX, this.centerY + xLenY);
        ctx.strokeStyle = 'rgba(236, 72, 153, 0.5)';
        ctx.stroke();
        ctx.fillStyle = '#ec4899';
        ctx.fillText('+X', this.centerX + xLenX - 20, this.centerY + xLenY + 15);

        // Y-axis (Horizontal right)
        ctx.beginPath();
        ctx.moveTo(this.centerX, this.centerY);
        ctx.lineTo(this.centerX + this.radius + 15, this.centerY);
        ctx.strokeStyle = 'rgba(168, 85, 247, 0.5)';
        ctx.stroke();
        ctx.fillStyle = '#a855f7';
        ctx.fillText('+Y', this.centerX + this.radius + 20, this.centerY + 4);

        ctx.restore();
    }

    drawVectorArrow(x, y, z) {
        const ctx = this.ctx;
        ctx.save();

        // Project 3D (x, y, z) to 2D canvas coordinates
        // Z is up (-Y in canvas), Y is right (+X in canvas), X is forward-left
        const projX = this.centerX + y * this.radius - x * this.radius * 0.4;
        const projY = this.centerY - z * this.radius + x * this.radius * 0.25;

        // Vector line
        ctx.beginPath();
        ctx.moveTo(this.centerX, this.centerY);
        ctx.lineTo(projX, projY);
        ctx.strokeStyle = '#00f2fe';
        ctx.lineWidth = 3;
        ctx.shadowColor = '#00f2fe';
        ctx.shadowBlur = 12;
        ctx.stroke();

        // Vector tip dot
        ctx.beginPath();
        ctx.arc(projX, projY, 6, 0, 2 * Math.PI);
        ctx.fillStyle = '#ffffff';
        ctx.fill();
        ctx.strokeStyle = '#00f2fe';
        ctx.lineWidth = 2;
        ctx.stroke();

        ctx.restore();
    }
}
