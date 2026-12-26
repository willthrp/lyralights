let isStarted = false;

const sliders = {
  r: document.getElementById('id_red_slider'),
  g: document.getElementById('id_green_slider'), // match your HTML id
  b: document.getElementById('id_blue_slider'),  // match your HTML id
  w: document.getElementById('id_white_slider'), // match your HTML id
};

document.querySelectorAll('.color_slider_container').forEach((container) => {
    const slider = container.querySelector('.color_slider');
    const label = container.querySelector('label');

    label.textContent = slider.value;
    slider.addEventListener('input', () => {
        label.textContent = slider.value;
        console.log(slider.id, " Value:", slider.value);
        sendColor();
        updateColorViewer()
    });

});

function updateColorViewer() {
    const colorViewer = document.querySelector('.target_color_circle');
    colorViewer.setAttribute('stroke', `rgb(${sliders.r.value}, ${sliders.g.value}, ${sliders.b.value})`);
    console.log(colorViewer);
}

function sendColor() {
  const r = sliders.r.value;
  const g = sliders.g.value;
  const b = sliders.b.value;
  const w = sliders.w.value;

  fetch(`/color?r=${r}&g=${g}&b=${b}&w=${w}`, { method: 'POST' });
}

function syncSliderLabels() {
  document.querySelectorAll('.color_slider_container').forEach((container) => {
    const slider = container.querySelector('.color_slider');
    const label = container.querySelector('label');
    label.textContent = slider.value;
  });
}

async function loadState() {
    try {
        const res = await fetch('/state'); // commands server to fetch the state and awaits its reply
        if (!res.ok) return; // Checks return code is ok (200-299)
        const state = await res.json(); // Reads the body text out of the HTTP response envelope, content is converted to JavaScript object accesible with dot notation

        isStarted = state.isStarted;
        sliders.r.value = state.r;
        sliders.g.value = state.g;
        sliders.b.value = state.b;
        sliders.w.value = state.w;

        syncSliderLabels();
        updateColorViewer();
    } catch (err) {
    console.error('Failed to load state:', err);
    }
}

document.getElementById('func_1').addEventListener('click', () => {
    if (!isStarted) {
        isStarted = true;
        fetch('/on', { method: 'POST' });
        console.log('isStarted is now ', isStarted);
    } else {
        console.log('isStarted is already ', isStarted);
    }
});

document.getElementById('func_2').addEventListener('click', () => {
    if (isStarted) {
        isStarted = false;
        fetch('/off', { method: 'POST' });
        console.log('isStarted is now ', isStarted);
        } else {
            console.log('isStarted is already ', isStarted);
    }
});

updateColorViewer();
loadState();


