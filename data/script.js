let isStarted = false;
let isStartedFalseCount = 0;
let isStartedTrueCount = 0;

const redSlider = document.querySelector('#id_red_slider');
const greenSlider = document.querySelector('#id_green_slider');
const blueSlider = document.querySelector('#id_blue_slider');
const whiteSlider = document.querySelector('#id_white_slider');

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


const sayings = [
    "would you please cut that shit out",
    "fuck off",
    "dude please",
    "your incessant clicking is pissing me the fuck off",
    "you were already told this shit is taken care of",
    "you obviously didn't get the message",
    "hey, dumb fuck, pay attention",
    "sharp as a marble this one",
    "abre los ojos"
]

function updateColorViewer() {
    const colorViewer = document.querySelector('.target_color_circle');
    colorViewer.setAttribute('stroke', `rgb(${redSlider.value}, ${greenSlider.value}, ${blueSlider.value})`);
    console.log(colorViewer);
}

function sendColor() {
  const r = sliders.r.value;
  const g = sliders.g.value;
  const b = sliders.b.value;
  const w = sliders.w.value;

  fetch(`/color?r=${r}&g=${g}&b=${b}&w=${w}`, { method: 'POST' });
}

function getRandomInt(min, max) {
  return Math.floor(Math.random() * (max - min + 1)) + min;
}

document.getElementById('func_1').addEventListener('click', () => {
    if (!isStarted) {
        isStarted = true;
        fetch('/on', { method: 'POST' });
        console.log('isStarted is now ', isStarted);
        isStartedTrueCount = 0;
    } else if (isStartedTrueCount > 0) {
        isStartedTrueCount += 1;
        if (isStartedTrueCount > 10) {
            console.log("alright ur done");
            isStarted = false;
            isStartedTrueCount = 0;
            console.log("because you're an indiot, isStarted is now", isStarted);
        } else {
            console.log(sayings[getRandomInt(0, sayings.length-1)], isStartedTrueCount)
        }
    } else {
        console.log('isStarted is already ', isStarted);
        isStartedTrueCount += 1;
    }
});

document.getElementById('func_2').addEventListener('click', () => {
    if (isStarted) {
        isStarted = false;
        fetch('/off', { method: 'POST' });
        console.log('isStarted is now ', isStarted);
        isStartedFalseCount = 0;
    } else if (isStartedFalseCount > 0) {
        isStartedFalseCount += 1;
        if (isStartedFalseCount > 10) {
            console.log("alright ur done");
            isStarted = true;
            isStartedFalseCount = 0;
            console.log("because you're an indiot, isStarted is now", isStarted);
        } else {
            console.log(sayings[getRandomInt(0, sayings.length-1)])
        }
    } else {
        console.log('isStarted is already ', isStarted);
        isStartedFalseCount += 1;
    }
});



