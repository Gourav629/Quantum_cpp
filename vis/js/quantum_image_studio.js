/**
 * Quantum Image Processing Studio Engine & Dynamic Resolution Converter
 */
document.addEventListener('DOMContentLoaded', () => {
    let gridSize = 8; // Default 8x8 image = 64 pixels
    let numPixels = gridSize * gridSize;
    let posQubits = Math.log2(numPixels);
    let totalQubits = posQubits + 1;

    let originalPixels = new Array(numPixels).fill(128);
    let currentFRQIState = [];
    let processedFRQIState = [];

    // Canvas Elements
    const canvasOrig = document.getElementById('canvasOriginal');
    const canvasProc = document.getElementById('canvasQuantumProcessed');
    const canvasRec = document.getElementById('canvasReconstructed');

    const ctxOrig = canvasOrig.getContext('2d');
    const ctxProc = canvasProc.getContext('2d');
    const ctxRec = canvasRec.getContext('2d');

    let uploadedImgElement = null; // Store uploaded image element if present

    function updateGridDimensions(newSize) {
        gridSize = newSize;
        numPixels = gridSize * gridSize;
        posQubits = Math.log2(numPixels);
        totalQubits = posQubits + 1;
        originalPixels = new Array(numPixels).fill(128);
    }

    // 1. Initialize Sample Images
    function loadSamplePattern(patternName) {
        if (patternName === 'checkerboard') {
            for (let r = 0; r < gridSize; r++) {
                for (let c = 0; c < gridSize; c++) {
                    const idx = r * gridSize + c;
                    originalPixels[idx] = ((r + c) % 2 === 0) ? 255 : 0;
                }
            }
        } else if (patternName === 'gradient') {
            for (let r = 0; r < gridSize; r++) {
                for (let c = 0; c < gridSize; c++) {
                    const idx = r * gridSize + c;
                    originalPixels[idx] = Math.round(((r + c) / (2 * (gridSize - 1))) * 255);
                }
            }
        } else if (patternName === 'cross') {
            const midStart = Math.floor(gridSize / 3);
            const midEnd = Math.floor((2 * gridSize) / 3);
            for (let r = 0; r < gridSize; r++) {
                for (let c = 0; c < gridSize; c++) {
                    const idx = r * gridSize + c;
                    originalPixels[idx] = (r >= midStart && r <= midEnd || c >= midStart && c <= midEnd) ? 255 : 0;
                }
            }
        }
        renderOriginalCanvas();
        encodeFRQIState();
    }

    // 2. Process Uploaded Image to current gridSize
    function processUploadedImage(img) {
        const tempCanvas = document.createElement('canvas');
        tempCanvas.width = gridSize;
        tempCanvas.height = gridSize;
        const tempCtx = tempCanvas.getContext('2d');
        tempCtx.drawImage(img, 0, 0, gridSize, gridSize);

        const imgData = tempCtx.getImageData(0, 0, gridSize, gridSize);
        for (let i = 0; i < numPixels; i++) {
            const r = imgData.data[i * 4];
            const g = imgData.data[i * 4 + 1];
            const b = imgData.data[i * 4 + 2];
            originalPixels[i] = Math.round(0.299 * r + 0.587 * g + 0.114 * b);
        }

        renderOriginalCanvas();
        encodeFRQIState();
    }

    // 3. Render Original Canvas
    function renderOriginalCanvas() {
        ctxOrig.clearRect(0, 0, canvasOrig.width, canvasOrig.height);
        const pSize = canvasOrig.width / gridSize;

        for (let r = 0; r < gridSize; r++) {
            for (let c = 0; c < gridSize; c++) {
                const idx = r * gridSize + c;
                const val = originalPixels[idx];
                ctxOrig.fillStyle = `rgb(${val}, ${val}, ${val})`;
                ctxOrig.fillRect(c * pSize, r * pSize, pSize, pSize);

                if (gridSize <= 16) {
                    ctxOrig.strokeStyle = 'rgba(0, 242, 254, 0.2)';
                    ctxOrig.lineWidth = 0.5;
                    ctxOrig.strokeRect(c * pSize, r * pSize, pSize, pSize);
                }
            }
        }
        document.getElementById('metaOriginal').textContent = `Resolution: ${gridSize} x ${gridSize} pixels | Total: ${numPixels} Pixels`;
    }

    // 4. Handle File Upload
    document.getElementById('fileInput').addEventListener('change', (e) => {
        const file = e.target.files[0];
        if (!file) return;

        const reader = new FileReader();
        reader.onload = (event) => {
            uploadedImgElement = new Image();
            uploadedImgElement.onload = () => {
                processUploadedImage(uploadedImgElement);
                alert(`Uploaded image successfully converted to ${gridSize}x${gridSize} (${numPixels} quantum pixels, ${totalQubits} qubits)!`);
            };
            uploadedImgElement.src = event.target.result;
        };
        reader.readAsDataURL(file);
    });

    // 5. Handle Resolution Selection
    document.getElementById('gridResolutionSelect').addEventListener('change', (e) => {
        const newSize = parseInt(e.target.value) || 8;
        updateGridDimensions(newSize);

        if (uploadedImgElement) {
            processUploadedImage(uploadedImgElement);
        } else {
            loadSamplePattern(document.getElementById('sampleImageSelect').value);
        }
    });

    // 6. Encode FRQI Quantum StateVector
    function encodeFRQIState() {
        const dim = 1 << totalQubits;
        currentFRQIState = new Array(dim).fill(0).map(() => ({ re: 0, im: 0 }));

        const normFactor = 1.0 / Math.sqrt(numPixels);

        let diracString = `|Ψ_FRQI⟩ = 1/${Math.sqrt(numPixels).toFixed(0)} Σ (\n`;

        for (let i = 0; i < numPixels; i++) {
            const val = originalPixels[i];
            const theta = (val / 255.0) * (Math.PI / 2.0);

            const cosTheta = Math.cos(theta);
            const sinTheta = Math.sin(theta);

            currentFRQIState[2 * i] = { re: normFactor * cosTheta, im: 0 };
            currentFRQIState[2 * i + 1] = { re: normFactor * sinTheta, im: 0 };

            if (i < 8) { // Show first 8 terms in Dirac notation
                const posBin = i.toString(2).padStart(posQubits, '0');
                diracString += `  (${cosTheta.toFixed(2)}|0⟩ + ${sinTheta.toFixed(2)}|1⟩)|${posBin}⟩\n`;
            }
        }
        if (numPixels > 8) diracString += `  ... + [${numPixels - 8} remaining pixel states]\n`;
        diracString += ')';

        document.getElementById('diracQipState').textContent = diracString;
        document.getElementById('metaQuantum').textContent = `Total Qubits: ${totalQubits} (1 Color + ${posQubits} Position) | State Space: 2^${totalQubits} = ${dim} Dimensions`;

        processedFRQIState = JSON.parse(JSON.stringify(currentFRQIState));
        renderCanvasFromFRQI(processedFRQIState, ctxProc);
        document.getElementById('metaProcessed').textContent = 'Algorithm: FRQI Quantum State Encoded';
    }

    // 7. Render Canvas from Quantum FRQI StateVector
    function renderCanvasFromFRQI(state, ctx) {
        ctx.clearRect(0, 0, canvasProc.width, canvasProc.height);
        const pSize = canvasProc.width / gridSize;

        for (let r = 0; r < gridSize; r++) {
            for (let c = 0; c < gridSize; c++) {
                const idx = r * gridSize + c;
                const c0 = state[2 * idx] || { re: 0, im: 0 };
                const c1 = state[2 * idx + 1] || { re: 0, im: 0 };

                const p0 = c0.re * c0.re + c0.im * c0.im;
                const p1 = c1.re * c1.re + c1.im * c1.im;

                const norm = p0 + p1;
                const ratio = norm > 0.0001 ? (p1 / norm) : 0.0;
                const val = Math.round(ratio * 255);

                ctx.fillStyle = `rgb(${val}, ${val}, ${val})`;
                ctx.fillRect(c * pSize, r * pSize, pSize, pSize);

                if (gridSize <= 16) {
                    ctx.strokeStyle = 'rgba(0, 242, 254, 0.4)';
                    ctx.lineWidth = 0.5;
                    ctx.strokeRect(c * pSize, r * pSize, pSize, pSize);
                }
            }
        }
    }

    // 8. Quantum Image Processing Algorithms
    document.getElementById('btnFRQIEncode').addEventListener('click', () => {
        encodeFRQIState();
    });

    document.getElementById('btnColorInvert').addEventListener('click', () => {
        for (let i = 0; i < numPixels; i++) {
            const temp = processedFRQIState[2 * i];
            processedFRQIState[2 * i] = processedFRQIState[2 * i + 1];
            processedFRQIState[2 * i + 1] = temp;
        }
        renderCanvasFromFRQI(processedFRQIState, ctxProc);
        document.getElementById('metaProcessed').textContent = 'Algorithm: Quantum Color Inversion (Pauli-X on Color Qubit)';
    });

    document.getElementById('btnEdgeDetect').addEventListener('click', () => {
        const newPixels = new Array(numPixels).fill(0);
        for (let r = 0; r < gridSize; r++) {
            for (let c = 0; c < gridSize; c++) {
                const idx = r * gridSize + c;
                const rightIdx = r * gridSize + Math.min(gridSize - 1, c + 1);
                const downIdx = Math.min(gridSize - 1, r + 1) * gridSize + c;

                const gradX = Math.abs(originalPixels[rightIdx] - originalPixels[idx]);
                const gradY = Math.abs(originalPixels[downIdx] - originalPixels[idx]);
                newPixels[idx] = Math.min(255, Math.round(Math.sqrt(gradX * gradX + gradY * gradY) * 2.0));
            }
        }

        const normFactor = 1.0 / Math.sqrt(numPixels);
        for (let i = 0; i < numPixels; i++) {
            const theta = (newPixels[i] / 255.0) * (Math.PI / 2.0);
            processedFRQIState[2 * i] = { re: normFactor * Math.cos(theta), im: 0 };
            processedFRQIState[2 * i + 1] = { re: normFactor * Math.sin(theta), im: 0 };
        }

        renderCanvasFromFRQI(processedFRQIState, ctxProc);
        document.getElementById('metaProcessed').textContent = 'Algorithm: Quantum Hadamard Edge Detection';
    });

    document.getElementById('btnThreshold').addEventListener('click', () => {
        for (let i = 0; i < numPixels; i++) {
            const c1 = processedFRQIState[2 * i + 1];
            const p1 = c1.re * c1.re + c1.im * c1.im;
            const isHigh = p1 > (1.0 / (2.0 * numPixels));

            const normFactor = 1.0 / Math.sqrt(numPixels);
            const theta = isHigh ? Math.PI / 2.0 : 0.0;

            processedFRQIState[2 * i] = { re: normFactor * Math.cos(theta), im: 0 };
            processedFRQIState[2 * i + 1] = { re: normFactor * Math.sin(theta), im: 0 };
        }
        renderCanvasFromFRQI(processedFRQIState, ctxProc);
        document.getElementById('metaProcessed').textContent = 'Algorithm: Quantum Intensity Thresholding';
    });

    // 9. Quantum-to-Classical Image Reconstruction (Monte Carlo Measurement Shots)
    document.getElementById('btnReconstructImage').addEventListener('click', () => {
        const shots = parseInt(document.getElementById('qipShotSelect').value) || 1024;
        ctxRec.clearRect(0, 0, canvasRec.width, canvasRec.height);
        const pSize = canvasRec.width / gridSize;

        for (let r = 0; r < gridSize; r++) {
            for (let c = 0; c < gridSize; c++) {
                const idx = r * gridSize + c;
                const c0 = processedFRQIState[2 * idx] || { re: 0, im: 0 };
                const c1 = processedFRQIState[2 * idx + 1] || { re: 0, im: 0 };

                const p0 = c0.re * c0.re + c0.im * c0.im;
                const p1 = c1.re * c1.re + c1.im * c1.im;
                const norm = p0 + p1;
                const prob1 = norm > 0.0001 ? (p1 / norm) : 0.0;

                let count1 = 0;
                for (let s = 0; s < shots; s++) {
                    if (Math.random() < prob1) count1++;
                }

                const recVal = Math.round((count1 / shots) * 255);

                ctxRec.fillStyle = `rgb(${recVal}, ${recVal}, ${recVal})`;
                ctxRec.fillRect(c * pSize, r * pSize, pSize, pSize);

                if (gridSize <= 16) {
                    ctxRec.strokeStyle = 'rgba(0, 242, 254, 0.4)';
                    ctxRec.lineWidth = 0.5;
                    ctxRec.strokeRect(c * pSize, r * pSize, pSize, pSize);
                }
            }
        }

        document.getElementById('metaReconstructed').textContent = `Reconstructed from ${shots} Monte Carlo Quantum Measurement Shots`;
    });

    document.getElementById('sampleImageSelect').addEventListener('change', (e) => {
        uploadedImgElement = null;
        loadSamplePattern(e.target.value);
    });

    // Initial load: 8x8 Grid
    updateGridDimensions(8);
    loadSamplePattern('checkerboard');
});
