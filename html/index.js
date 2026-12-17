let ws;
var loc = false,
  locip,
  locproto = "http:";

function getURL(path) {
  return "http://4.3.2.1" + path;
  return (loc ? locproto + "//" + locip : "") + path;
}

function onLoad() {
  let l = window.location;
  if (l.protocol == "file:") {
    loc = true;
    locip = localStorage.getItem("locIp");
    if (!locip) {
      locip = prompt("File Mode. Please enter WLED IP!");
      localStorage.setItem("locIp", locip);
    }
  } else {
    // detect reverse proxy and/or HTTPS
    let pathn = l.pathname;
    let paths = pathn.slice(1, pathn.endsWith("/") ? -1 : undefined).split("/");
    //if (paths[0]==="sliders") paths.shift();
    //while (paths[0]==="") paths.shift();
    locproto = l.protocol;
    locip = l.hostname + (l.port ? ":" + l.port : "");
    if (paths.length > 0 && paths[0] !== "") {
      loc = true;
      locip += "/" + paths[0];
    } else if (locproto === "https:") {
      loc = true;
    }
  }
  locip = "4.3.2.1";
  ws = new WebSocket("ws://" + locip + "/ws");
  ws.binaryType = "arraybuffer";
  ws.onmessage = handleWsMessage;
  ws.onopen = function (event) {
    console.log("Connected to WLED");
    ws.send(JSON.stringify({ lv: true }));
  };
}

function handleWsMessage(event) {
  console.log(event.data);
  if (event.data instanceof ArrayBuffer) {
    let leds = new Uint8Array(event.data);
    // console.log(leds);
    let len = leds.length;
    let str = "linear-gradient(90deg,";
    if (leds[0] != 76) return; //'L'
    for (i = 2; i < len; i += 3 * 4) {
      if (gId("led" + i)) {
        gId("led" + i).style.backgroundColor = `rgb(${leds[i]},${leds[i + 1]},${
          leds[i + 2]
        })`;
      } else {
        let div = document.createElement("div");
        div.style.width = "50px";
        div.style.height = "50px";
        div.id = "led" + i;
        div.style.borderRadius = "50%";
        div.style.backgroundColor = `rgb(${leds[i]},${leds[i + 1]},${
          leds[i + 2]
        })`;
        document.getElementById("canv").appendChild(div);
      }
      // str += `rgb(${leds[i]},${leds[i + 1]},${leds[i + 2]})`;
      // if (i < len - 3) str += ",";
    }
    // str += ")";
    // document.getElementById("canv").style.background = str;
  } else {
    var json = JSON.parse(event.data);
    if (json.state) {
      gId("sliderBri").value = json.state.bri;
      setPicker(`rgb(${json.state.r},${json.state.g},${json.state.b})`);
      updatePSliders();
      console.log(event.data);
    }
  }
}

// sr 0: from RGB sliders, 1: from picker, 2: from hex
function setColor(sr) {
  // var cd = gId("csl").children; // color slots
  // let cdd = cd[csel].dataset;
  let w = 0,
    r,
    g,
    b;
  if (sr == 1) cpick.color.setChannel("hsv", "v", 100);
  var col = cpick.color.rgb;
  console.log(col);
  // cdd.r = r = hasRGB ? col.r : w;
  // cdd.g = g = hasRGB ? col.g : w;
  // cdd.b = b = hasRGB ? col.b : w;
  // cdd.w = w;
  // setCSL(cd[csel]);
  var obj = { col: [col.r, col.g, col.b] };
  // obj.seg.col[csel] = [r, g, b, w];
  requestJson(obj);
}

function fromRgb() {
  var r = gId("sliderR").value;
  var g = gId("sliderG").value;
  var b = gId("sliderB").value;
  setPicker(`rgb(${r},${g},${b})`);
}

function fromV() {
  cpick.color.setChannel("hsv", "v", gId("sliderV").value);
}

function setBri() {
  var obj = { bri: parseInt(gId("sliderBri").value) };
  requestJson(obj);
}

function setPicker(rgb) {
  var c = new iro.Color(rgb);
  if (c.value > 0) cpick.color.set(c);
  else cpick.color.setChannel("hsv", "v", 0);
  // updateTrail(gId("sliderR"));
  // updateTrail(gId("sliderG"));
  // updateTrail(gId("sliderB"));
}

var jsonTimeout;
function requestJson(command = null) {
  var req = null;
  var type = command ? "post" : "get";
  if (command) {
    req = JSON.stringify(command);
  }

  fetch(getURL("/json/si"), {
    method: type,
    headers: {
      "Content-type": "application/json; charset=UTF-8",
    },
    body: req,
  })
    .then((res) => {
      clearTimeout(jsonTimeout);
      jsonTimeout = null;
      // if (!res.ok) showErrorToast();
      return res.json();
    })
    .then((json) => {
      lastUpdate = new Date();
      clearErrorToast(3000);
      gId("connind").style.backgroundColor = "var(--c-g)";
      // if (!json) {
      //   showToast("Empty response", true);
      //   return;
      // }
      if (json.success) return;
      if (json.info) {
        let i = json.info;
        parseInfo(i);
        populatePalettes(i);
        if (isInfo) populateInfo(i);
      }
      var s = json.state ? json.state : json;
      readState(s);
    })
    .catch((e) => {
      // showToast(e, true);
    });
}

function updatePSliders() {
  // update RGB sliders
  var col = cpick.color.rgb;
  gId("sliderR").value = col.r;
  gId("sliderG").value = col.g;
  gId("sliderB").value = col.b;
}

var d = document;
function gId(c) {
  return d.getElementById(c);
}

function test() {
  fetch(getURL("/test"), {
    method: "get",
  });
}
