import { Gauge, Layers, Timer } from "lucide-react";
import { clsx } from "clsx";
import { twMerge } from "tailwind-merge";
import { useEffect, useState } from "react";

import { ChromePicker, ColorResult } from "react-color";
import {
  Dialog,
  DialogClose,
  DialogContent,
  DialogDescription,
  DialogHeader,
  DialogTitle,
  DialogTrigger,
} from "./components/ui/dialog";
import { cn } from "./lib/utils";

import {
  Popover,
  PopoverContent,
  PopoverTrigger,
} from "./components/ui/popover";

// Modal.setAppElement("#root");

function Button({
  children,
  className,
  ...props
}: React.HTMLAttributes<HTMLButtonElement>) {
  return (
    <button
      className={clsx(
        twMerge(
          "bg-[#188FB6] hover:bg-[#0F5F79] text-white font-bold py-2 px-4 rounded transition-all"
        ),
        className
      )}
      {...props}
    >
      {children}
    </button>
  );
}

function Card({
  title,
  content,
  Icon,
  selected,
  start,
  levels,
  enabledSegments,
  minRoll: minRollProp,
  crashRoundUp: crashRoundUpProp,
  crashSixChance: crashSixChanceProp,
  stackStartInterval: stackStartIntervalProp,
  stackSpeedIncrease: stackSpeedIncreaseProp,
  bakOffTime: bakOffTimeProp,
}: {
  title: string;
  content: string;
  Icon: JSX.Element;
  selected: boolean;
  start: (
    levels?: number,
    enabledSegments?: number,
    minRoll?: number,
    crashRoundUp?: boolean,
    crashSixChance?: number,
    stackStartInterval?: number,
    stackSpeedIncrease?: number,
    bakOffTime?: number
  ) => void;
  enabledSegments?: number;
  levels?: number;
  minRoll?: number;
  crashRoundUp?: boolean;
  crashSixChance?: number;
  stackStartInterval?: number;
  stackSpeedIncrease?: number;
  bakOffTime?: number;
}) {
  const [target, setTarget] = useState(levels);
  const [mask, setMask] = useState(enabledSegments ?? 63);
  const [minRoll, setMinRoll] = useState(minRollProp ?? 1);
  const [roundUpCrashRing, setRoundUpCrashRing] = useState(crashRoundUpProp ?? true);
  const [sixChance, setSixChance] = useState(crashSixChanceProp ?? 17);
  const [stackStartInterval, setStackStartInterval] = useState(stackStartIntervalProp ?? 300);
  const [stackSpeedIncrease, setStackSpeedIncrease] = useState(stackSpeedIncreaseProp ?? 20);
  const [bakOffTime, setBakOffTime] = useState(bakOffTimeProp ?? 120);
  return (
    <Dialog onOpenChange={(open) => {
      if (open) {
        setTarget(levels);
        setMask(enabledSegments ?? 63);
        setMinRoll(minRollProp ?? 1);
        setRoundUpCrashRing(crashRoundUpProp ?? true);
        setSixChance(crashSixChanceProp ?? 17);
        setStackStartInterval(stackStartIntervalProp ?? 300);
        setStackSpeedIncrease(stackSpeedIncreaseProp ?? 20);
        setBakOffTime(bakOffTimeProp ?? 120);
      }
    }}>
      <DialogTrigger asChild>
        <div
          className={cn(
            "bg-[#21252A] min-h-24 rounded-[20px] shadow-lg p-4 flex text-white gap-3 hover:bg-[#111416] cursor-pointer transition-all",
            selected && "ring-[#2cd843] ring-2"
          )}
        >
          <div className="w-16 h-16 rounded-lg flex items-center justify-center  shrink-0">
            {Icon}
            {/* <i className={cn(icon, "text-[48px]")}></i> */}
          </div>
          <div>
            <div className="font-bold">{title}</div>
            <div className="text-sm">{content}</div>
          </div>
        </div>
      </DialogTrigger>
      <DialogContent className="bg-[#21252A] border-[#21252A] text-white max-h-[90dvh] overflow-y-auto">
        <DialogHeader className="text-left">
          <DialogTitle>{title}</DialogTitle>
          <DialogDescription>
            {content}
          </DialogDescription>
        </DialogHeader>
        {levels !== undefined && (
          <label className="flex items-center justify-between gap-4">
            Aantal keer per glas
            <select className="rounded bg-black p-2" value={target ?? levels}
              onChange={(event) => setTarget(Number(event.target.value))}>
              {Array.from({ length: 14 }, (_, i) => (
                <option key={i} value={i + 1}>{i + 1}</option>
              ))}
            </select>
          </label>
        )}
        {(enabledSegments !== undefined || minRollProp !== undefined) && (
          <fieldset>
            <legend className="mb-2 font-medium">
              {minRollProp !== undefined ? "Minimale worp" : "Actieve glazen"}
            </legend>
            <div className="grid grid-cols-6 gap-2">
              {Array.from({ length: 6 }, (_, index) => {
                const bit = 1 << index;
                const active = minRollProp !== undefined
                  ? index + 1 >= minRoll
                  : Boolean(mask & bit);
                return (
                  <button
                    key={index}
                    type="button"
                    aria-label={minRollProp !== undefined
                      ? `Worp vanaf ${index + 1}`
                      : `Glas ${index + 1}`}
                    aria-pressed={active}
                    disabled={minRollProp === undefined && mask === bit}
                    onClick={() => minRollProp !== undefined
                      ? setMinRoll(index + 1)
                      : setMask(mask ^ bit)}
                    className={cn(
                      "h-11 rounded-lg border font-bold",
                      active ? "bg-[#0F5F79] border-cyan-300" : "border-gray-600 text-gray-400 line-through"
                    )}
                  >
                    {index + 1}
                  </button>
                );
              })}
            </div>
            <p className="mt-3 text-sm text-gray-300">
              {minRollProp !== undefined
                ? "Kies het laagste nummer dat mag worden gegooid. Dit nummer en alle hogere nummers blijven actief."
                : <>Kies minimaal één glas. Een vol glas dat wordt geraakt, maakt
                    zich leeg en draait tot de volgende druk op de spelknop; die start
                    de volgende ronde.
                    Houd de knop één seconde ingedrukt en laat los om alles te resetten.</>}
            </p>
          </fieldset>
        )}
        {crashRoundUpProp !== undefined && crashSixChanceProp !== undefined && (
          <fieldset className="space-y-4">
            <legend className="mb-2 font-medium">Crashinstellingen</legend>
            <label className="flex items-center justify-between gap-4">
              <span>Alles of niets</span>
              <input
                type="checkbox"
                className="size-5 accent-[#188FB6]"
                checked={!roundUpCrashRing}
                onChange={(event) => setRoundUpCrashRing(!event.target.checked)}
              />
            </label>
            <p className="-mt-2 text-sm text-gray-300">
              Aan: bereikte rijen blijven rood en de rest pulseert rood. Uit:
              de cirkel waarin je crasht wordt volledig rood.
            </p>
            <div>
              <div className="mb-1 flex justify-between gap-4">
                <label htmlFor="crash-six-chance">Kans op een zes</label>
                <span>{sixChance}%</span>
              </div>
              <input
                id="crash-six-chance"
                type="range"
                className="w-full accent-[#188FB6]"
                min={0}
                max={100}
                step={1}
                value={sixChance}
                onChange={(event) => setSixChance(Number(event.target.value))}
              />
              <p className="mt-1 text-sm text-gray-300">
                Als er geen zes valt, crasht het spel op een willekeurige rij.
              </p>
            </div>
          </fieldset>
        )}
        {stackStartIntervalProp !== undefined && stackSpeedIncreaseProp !== undefined && (
          <fieldset className="space-y-4">
            <legend className="mb-2 font-medium">Snelheidsinstellingen</legend>
            <div>
              <div className="mb-1 flex justify-between gap-4">
                <label htmlFor="stack-start-interval">Startsnelheid</label>
                <span>{stackStartInterval} ms per stap</span>
              </div>
              <input
                id="stack-start-interval"
                type="range"
                className="w-full accent-[#188FB6]"
                min={100}
                max={1000}
                step={25}
                value={stackStartInterval}
                onChange={(event) => setStackStartInterval(Number(event.target.value))}
              />
            </div>
            <div>
              <div className="mb-1 flex justify-between gap-4">
                <label htmlFor="stack-speed-increase">Versnelling per ronde</label>
                <span>{stackSpeedIncrease}%</span>
              </div>
              <input
                id="stack-speed-increase"
                type="range"
                className="w-full accent-[#188FB6]"
                min={5}
                max={100}
                step={5}
                value={stackSpeedIncrease}
                onChange={(event) => setStackSpeedIncrease(Number(event.target.value))}
              />
            </div>
            <p className="-mt-2 text-sm text-gray-300">
              Elke volgende ronde beweegt de groep dit percentage sneller dan
              de vorige ronde.
            </p>
          </fieldset>
        )}
        {bakOffTimeProp !== undefined && (
          <fieldset>
            <legend className="mb-2 font-medium">Bak-off instellingen</legend>
            <div className="mb-1 flex justify-between gap-4">
              <label htmlFor="bak-off-time">Tijd per speler</label>
              <span>{Math.floor(bakOffTime / 60)}:{String(bakOffTime % 60).padStart(2, "0")}</span>
            </div>
            <input
              id="bak-off-time"
              type="range"
              className="w-full accent-[#188FB6]"
              min={30}
              max={900}
              step={30}
              value={bakOffTime}
              onChange={(event) => setBakOffTime(Number(event.target.value))}
            />
            <p className="mt-1 text-sm text-gray-300">
              Stel de kloktijd voor elke speler in.
            </p>
          </fieldset>
        )}
        <DialogClose asChild>
          <Button onClick={() => start(target ?? levels, mask, minRoll, roundUpCrashRing, sixChance, stackStartInterval, stackSpeedIncrease, bakOffTime)}>
            Begin!
          </Button>
        </DialogClose>
      </DialogContent>
    </Dialog>
  );
}

function getURL(path: string) {
  return "http://4.3.2.1" + path;
  // return (loc ? locproto + "//" + locip : "") + path;
}

function requestJson(command: unknown) {
  let req = null;
  const type = command ? "post" : "get";
  if (command) {
    req = JSON.stringify(command);
  }

  fetch(getURL("/json/si"), {
    method: type,
    headers: {
      "Content-type": "application/json; charset=UTF-8",
    },
    body: req,
  });
  // .then((res) => {
  //   clearTimeout(jsonTimeout);
  //   jsonTimeout = null;
  //   // if (!res.ok) showErrorToast();
  //   return res.json();
  // })
  // .then((json) => {
  //   lastUpdate = new Date();
  //   clearErrorToast(3000);
  //   gId("connind").style.backgroundColor = "var(--c-g)";
  //   // if (!json) {
  //   //   showToast("Empty response", true);
  //   //   return;
  //   // }
  //   if (json.success) return;
  //   if (json.info) {
  //     let i = json.info;
  //     parseInfo(i);
  //     populatePalettes(i);
  //     if (isInfo) populateInfo(i);
  //   }
  //   var s = json.state ? json.state : json;
  //   readState(s);
  // })
  // .catch((e) => {
  //   // showToast(e, true);
  // });
}

function useWs() {
  const locip = "4.3.2.1";
  const [lastMessage, setLastMessage] = useState<MessageEvent | null>(null);

  useEffect(() => {
    const ws = new WebSocket("ws://" + locip + "/ws");
    ws.binaryType = "arraybuffer";
    ws.onmessage = handleWsMessage;
    ws.onopen = function () {
      console.log("Connected to WLED");
      ws.send(JSON.stringify({ lv: true }));
    };

    function handleWsMessage(event: MessageEvent) {
      setLastMessage(event);
    }

    return () => {
      ws.close();
    };
  }, []);

  return { lastMessage };
}

function Alarm() {
  return (
    <svg
      xmlns="http://www.w3.org/2000/svg"
      width="48"
      height="48"
      fill="currentColor"
      className="bi bi-alarm text-[48px]"
      viewBox="0 0 16 16"
    >
      <path d="M8.5 5.5a.5.5 0 0 0-1 0v3.362l-1.429 2.38a.5.5 0 1 0 .858.515l1.5-2.5A.5.5 0 0 0 8.5 9z" />
      <path d="M6.5 0a.5.5 0 0 0 0 1H7v1.07a7.001 7.001 0 0 0-3.273 12.474l-.602.602a.5.5 0 0 0 .707.708l.746-.746A6.97 6.97 0 0 0 8 16a6.97 6.97 0 0 0 3.422-.892l.746.746a.5.5 0 0 0 .707-.708l-.601-.602A7.001 7.001 0 0 0 9 2.07V1h.5a.5.5 0 0 0 0-1zm1.038 3.018a6 6 0 0 1 .924 0 6 6 0 1 1-.924 0M0 3.5c0 .753.333 1.429.86 1.887A8.04 8.04 0 0 1 4.387 1.86 2.5 2.5 0 0 0 0 3.5M13.5 1c-.753 0-1.429.333-1.887.86a8.04 8.04 0 0 1 3.527 3.527A2.5 2.5 0 0 0 13.5 1" />
    </svg>
  );
}
function Palette() {
  return (
    <svg
      xmlns="http://www.w3.org/2000/svg"
      width="16"
      height="16"
      fill="currentColor"
      className="bi bi-palette"
      viewBox="0 0 16 16"
    >
      <path d="M8 5a1.5 1.5 0 1 0 0-3 1.5 1.5 0 0 0 0 3m4 3a1.5 1.5 0 1 0 0-3 1.5 1.5 0 0 0 0 3M5.5 7a1.5 1.5 0 1 1-3 0 1.5 1.5 0 0 1 3 0m.5 6a1.5 1.5 0 1 0 0-3 1.5 1.5 0 0 0 0 3" />
      <path d="M16 8c0 3.15-1.866 2.585-3.567 2.07C11.42 9.763 10.465 9.473 10 10c-.603.683-.475 1.819-.351 2.92C9.826 14.495 9.996 16 8 16a8 8 0 1 1 8-8m-8 7c.611 0 .654-.171.655-.176.078-.146.124-.464.07-1.119-.014-.168-.037-.37-.061-.591-.052-.464-.112-1.005-.118-1.462-.01-.707.083-1.61.704-2.314.369-.417.845-.578 1.272-.618.404-.038.812.026 1.16.104.343.077.702.186 1.025.284l.028.008c.346.105.658.199.953.266.653.148.904.083.991.024C14.717 9.38 15 9.161 15 8a7 7 0 1 0-7 7" />
    </svg>
  );
}
function Glass() {
  return (
    <svg
      width="48"
      height="48"
      fill="currentColor"
      viewBox="-42 0 300 300"
      xmlns="http://www.w3.org/2000/svg"
    >
      <path
        fill-rule="evenodd"
        clip-rule="evenodd"
        d="M60.36 3.048C51.8963 4.20595 44.1017 5.66213 37.2 7.392L36.768 7.512C33.6015 8.31501 30.5438 9.18228 27.6438 10.1408C22.2769 11.9076 17.4438 13.952 13.44 16.32C7.968 19.56 0 25.824 0 36C0 37.104 0.0639998 38.16 0.24 39.168L23.016 256.8C23.3825 261.206 24.6958 265.481 26.8662 269.334C29.0367 273.186 32.013 276.524 35.592 279.12C47.304 287.28 71.448 300 107.832 300L108 300L108.168 300C144.552 300 168.696 287.28 180.408 279.12C183.987 276.524 186.963 273.186 189.134 269.334C191.304 265.481 192.618 261.206 192.984 256.8L215.736 39.168C215.912 38.16 216 37.104 216 36C216 25.824 208.032 19.56 202.56 16.32C198.556 13.952 193.723 11.9075 188.356 10.1408C185.456 9.18227 182.398 8.315 179.232 7.512L178.8 7.392C171.898 5.66213 164.104 4.20596 155.64 3.048C145.87 1.71133 135.208 0.774914 123.989 0.320463C118.768 0.108982 113.427 0 108 0C103.728 0 99.5085 0.0674973 95.3587 0.199499C82.9121 0.595259 71.0971 1.57901 60.36 3.048ZM60.3046 68.9533L58.56 68.712C55.0757 68.2267 51.6044 67.6509 48.1491 66.9905C44.2964 66.2655 40.6377 65.4696 37.2 64.608C33.6829 63.7238 30.2004 62.7071 26.76 61.56L47.208 254.28C47.496 257.184 48.648 258.744 49.656 259.44C58.2083 265.405 77.6165 275.961 108 276C138.384 275.961 157.792 265.405 166.344 259.44C167.352 258.744 168.504 257.184 168.792 254.28L189.24 61.56C185.8 62.7071 182.317 63.7238 178.8 64.608C175.363 65.4696 171.704 66.2654 167.852 66.9903C164.396 67.6508 160.925 68.2267 157.44 68.712L155.695 68.9534C141.365 70.9167 125.11 72 108 72C90.8895 72 74.6343 70.9167 60.3046 68.9533ZM43.032 30.672C59.208 26.64 82.176 24 108 24C133.824 24 156.792 26.64 172.968 30.672C178.323 31.9037 183.511 33.6893 188.496 36C184.992 37.752 179.808 39.6 172.944 41.328C156.768 45.36 133.824 48 108 48C82.176 48 59.208 45.36 43.032 41.328C36.168 39.6 30.984 37.752 27.48 36C32.4651 33.6893 37.6772 31.9037 43.032 30.672Z"
      />
    </svg>
  );
}

function App() {
  const [ledState, setLedState] = useState<
    | {
        r: number;
        g: number;
        b: number;
      }[]
  >(Array.from({ length: 6 * 14 }, () => ({ r: 0, g: 0, b: 0 })));
  const {
    // sendMessage,
    lastMessage,
    // lastJsonMessage,
    // readyState,
    // getWebSocket,
    // lastMessageTime,
  } = useWs(); //useWebSocket("ws://" + locip + "/ws", { share: true });
  const [primaryColor, setPrimaryColor] = useState<ColorResult | null>({
    hex: "#FF0000",
    rgb: { r: 255, g: 0, b: 0, a: 1 },
    hsl: { h: 0, s: 100, l: 50, a: 1 },
  });
  const [secondaryColor, setSecondaryColor] = useState<ColorResult | null>(
    null
  );

  const [enabledSegments, setEnabledSegments] = useState(63);
  const [levels, setLevels] = useState(3);
  const [bierMinRoll, setBierMinRoll] = useState(1);
  const [crashRoundUp, setCrashRoundUp] = useState(true);
  const [crashSixChance, setCrashSixChance] = useState(17);
  const [stackStartInterval, setStackStartInterval] = useState(300);
  const [stackSpeedIncrease, setStackSpeedIncrease] = useState(20);
  const [bakOffTime, setBakOffTime] = useState(120);
  const [activeGamemode, setActiveGamemode] = useState<number>(-1);

  useEffect(() => {
    if (lastMessage !== null) {
      // if (getWebSocket() !== null) {
      //   console.log(getWebSocket().binaryType);
      //   getWebSocket().binaryType = "arraybuffer";
      //   console.log(getWebSocket().binaryType);
      // }
      if (lastMessage.data instanceof ArrayBuffer) {
        const leds = new Uint8Array(lastMessage.data);
        if (leds[0] !== 76 || leds.length !== 2 + 6 * 14 * 3) return;
        setLedState(Array.from({ length: 6 * 14 }, (_, i) => ({
          r: leds[2 + 3 * i],
          g: leds[3 + 3 * i],
          b: leds[4 + 3 * i],
        })));
      } else {
        const json = JSON.parse(lastMessage.data) as {
          state: {
            primary: { r: number; g: number; b: number };
            secondary: { r: number; g: number; b: number };
            bri: number;
            gamemode: number;
            levels: number;
            enabledSegments: number;
            bierMinRoll?: number;
            crashRoundUp?: boolean;
            crashSixChance?: number;
            stackStartInterval?: number;
            stackSpeedIncrease?: number;
            bakOffTime?: number;
          };
        };
        if (json.state) {
          setPrimaryColor({
            hex: `#${json.state.primary.r
              .toString(16)
              .padStart(2, "0")}${json.state.primary.g
              .toString(16)
              .padStart(2, "0")}${json.state.primary.b
              .toString(16)
              .padStart(2, "0")}`,
            rgb: json.state.primary,
            hsl: { h: 0, s: 100, l: 50, a: 1 },
          });
          setSecondaryColor({
            hex: `#${json.state.secondary.r
              .toString(16)
              .padStart(2, "0")}${json.state.secondary.g
              .toString(16)
              .padStart(2, "0")}${json.state.secondary.b
              .toString(16)
              .padStart(2, "0")}`,
            rgb: json.state.secondary,
            hsl: { h: 0, s: 100, l: 50, a: 1 },
          });

          setEnabledSegments(json.state.enabledSegments ?? 63);
          setLevels(json.state.levels ?? 3);
          setBierMinRoll(json.state.bierMinRoll ?? 1);
          setCrashRoundUp(json.state.crashRoundUp ?? true);
          setCrashSixChance(json.state.crashSixChance ?? 17);
          setStackStartInterval(json.state.stackStartInterval ?? 300);
          setStackSpeedIncrease(json.state.stackSpeedIncrease ?? 20);
          setBakOffTime(json.state.bakOffTime ?? 120);
          setActiveGamemode(json.state.gamemode);
        }
      }
    }
  }, [lastMessage]);

  const handlePrimaryColorChange = (color: ColorResult) => {
    setPrimaryColor(color);
    requestJson({
      primary: {
        r: color.rgb.r,
        g: color.rgb.g,
        b: color.rgb.b,
      },
    });
  };
  const handleSecondaryColorChange = (color: ColorResult) => {
    setSecondaryColor(color);
    requestJson({
      secondary: {
        r: color.rgb.r,
        g: color.rgb.g,
        b: color.rgb.b,
      },
    });
  };

  const handleStartGame = (
    id: number,
    levels?: number,
    enabledSegments?: number,
    bierMinRoll?: number,
    crashRoundUp?: boolean,
    crashSixChance?: number,
    stackStartInterval?: number,
    stackSpeedIncrease?: number,
    bakOffTime?: number
  ) => {
    // Start the game with the given id
    requestJson({
      gamemode: id,
      levels,
      enabledSegments,
      bierMinRoll,
      crashRoundUp,
      crashSixChance,
      stackStartInterval,
      stackSpeedIncrease,
      bakOffTime,
    });
  };

  return (
    <div className="w-full min-h-screen bg-gradient-to-b from-[#188FB6] to-[#0F5F79]">
      <header className="h-16 w-full bg-[#21252A] flex items-center justify-between px-8 text-white">
        <div className="w-4"></div>
        <div className="font-bold">KAPUTMACHEN</div>
        <div className="w-4 hover:scale-110 cursor-pointer">
          <Dialog>
            <DialogTrigger asChild>
              <div>
                <Palette />
              </div>
            </DialogTrigger>
            <DialogContent className="text-left bg-[#21252A] border-[#21252A] text-white">
              <DialogHeader className="text-left">
                <DialogTitle>Kleuren</DialogTitle>
                {/* <DialogDescription> */}
                <div>
                  <Popover>
                    <PopoverTrigger>
                      <div className="flex items-center">
                        <div className="p-1 bg-white rounded-[4px] inline-block">
                          <div
                            style={{
                              background: primaryColor
                                ? primaryColor.hex
                                : "#fff",
                            }}
                            className="size-4 rounded-[3px]"
                          ></div>
                        </div>
                        <div className="font-bold ml-2">Primarie kleur</div>
                      </div>
                    </PopoverTrigger>
                    <PopoverContent className="w-auto border-0 p-0 bg-[#21252A] rounded-xl overflow-hidden">
                      <ChromePicker
                        color={primaryColor ? primaryColor.rgb : undefined}
                        onChange={handlePrimaryColorChange}
                      />
                    </PopoverContent>
                  </Popover>
                </div>
                <div>
                  <Popover>
                    <PopoverTrigger>
                      <div className="flex items-center">
                        <div className="p-1 bg-white rounded-[4px] inline-block">
                          <div
                            style={{
                              background: secondaryColor
                                ? secondaryColor.hex
                                : "#fff",
                            }}
                            className="size-4 rounded-[3px]"
                          ></div>
                        </div>
                        <div className="font-bold ml-2">Secundaire kleur</div>
                      </div>
                    </PopoverTrigger>
                    <PopoverContent className="w-auto border-0 p-0 bg-[#21252A] rounded-xl overflow-hidden">
                      <ChromePicker
                        color={secondaryColor ? secondaryColor.rgb : undefined}
                        onChange={handleSecondaryColorChange}
                      />
                    </PopoverContent>
                  </Popover>
                </div>
                {/* </DialogDescription> */}
              </DialogHeader>
            </DialogContent>
          </Dialog>
        </div>
      </header>
      <div className="mx-auto grid max-w-6xl grid-cols-1 gap-4 px-4 pt-4 pb-[calc(20vw+2rem)] md:grid-cols-2">
        <Card
          title="Kaputmachen"
          content="Vul de glazen en kijk of je er een op moet drinken. Vul hem bij hoe je wil en zet hem terug!"
          Icon={<Glass />}
          selected={activeGamemode === 0 || activeGamemode === 2}
          levels={activeGamemode === 0 ? 1 : levels}
          enabledSegments={enabledSegments}
          start={(target, mask) => {
            const levelTarget = target ?? 1;
            handleStartGame(levelTarget === 1 ? 0 : 2, levelTarget, mask);
          }}
        />
        <Card
          title="Crash"
          content="Houd de knop ingedrukt en laat los vóór de crash. Winnen is uitdelen en verliezen is drinken en drinken is winnen!. Speel 'alles of niets' als je niet bang bent voor een crash."
          Icon={<Gauge size={48} />}
          selected={activeGamemode === 3}
          crashRoundUp={crashRoundUp}
          crashSixChance={crashSixChance}
          start={(_, __, ___, roundUp, sixChance) =>
            handleStartGame(3, undefined, undefined, undefined, roundUp, sixChance)}
        />
        <Card
          title="Bier Kwartier"
          content="Dobbel en drink het aantal bier voordat het kwartier om is."
          Icon={<Alarm />}
          selected={activeGamemode === 1}
          minRoll={bierMinRoll}
          start={(_, __, minRoll) => handleStartGame(1, undefined, undefined, minRoll)}
        />
        <Card
          title="Stapel"
          content="Stapel drie bewegende cirkels op de vorige laag. Alleen overlappende cirkels blijven staan. Hoe ver schop jij het?."
          Icon={<Layers size={48} />}
          selected={activeGamemode === 4}
          stackStartInterval={stackStartInterval}
          stackSpeedIncrease={stackSpeedIncrease}
          start={(_, __, ___, ____, _____, startInterval, speedIncrease) =>
            handleStartGame(4, undefined, undefined, undefined, undefined, undefined, startInterval, speedIncrease)}
        />
        <Card
          title="Bak-off"
          content="Kijk wie er moet beginnen en druk  om de klok te starten. Als je tijd op is, heb je veloren."
          Icon={<Timer size={48} />}
          selected={activeGamemode === 5}
          bakOffTime={bakOffTime}
          start={(_, __, ___, ____, _____, ______, _______, timeLimit) =>
            handleStartGame(5, undefined, undefined, undefined, undefined, undefined, undefined, undefined, timeLimit)}
        />
      </div>
      <div className="fixed bottom-0 left-0 right-0 bg-[#21252A] p-4 text-white grid grid-cols-6 gap-4">
        {Array.from({ length: 6 }).map((_, index1) => (
          <div
            key={index1}
            className="bg-black rounded-full size-full aspect-square flex items-center justify-center relative overflow-hidden"
          >
            <div className="size-full blur-md">
              {Array.from({ length: 14 }).map((_, index2) => (
                <div
                  key={index2}
                  className="aspect-square flex items-center justify-center absolute -left-[10%] -top-[10%] w-[120%] rounded-full rotate-180"
                  // -left-[10%] -top-[10%] w-[120%]
                  style={{
                    backgroundColor: `rgb(${
                      ledState[index1 * 14 + index2].r
                    }, ${ledState[index1 * 14 + index2].g}, ${
                      ledState[index1 * 14 + index2].b
                    })`,
                    clipPath: `polygon(${
                      50 + 0 * Math.cos((2 * Math.PI * index2) / 14)
                    }% ${50 + 0 * -Math.sin((2 * Math.PI * index2) / 14)}%, ${
                      50 +
                      60 * Math.cos((2 * Math.PI * index2) / 14 - Math.PI / 14)
                    }% ${
                      50 +
                      60 * -Math.sin((2 * Math.PI * index2) / 14 - Math.PI / 14)
                    }%, ${
                      50 +
                      60 *
                        Math.cos(
                          (2 * Math.PI * (index2 + 1)) / 14 - Math.PI / 14
                        )
                    }% ${
                      50 +
                      60 *
                        -Math.sin(
                          (2 * Math.PI * (index2 + 1)) / 14 - Math.PI / 14
                        )
                    }%)`,
                  }}
                ></div>
              ))}
            </div>
          </div>
        ))}
      </div>
    </div>
  );
}

export default App;
