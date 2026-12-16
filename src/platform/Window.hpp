#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include <SDL3/SDL.h>

#include "../misc/Logging.hpp"
#include "../rendering/FrameBuffer.hpp"
#include "../rendering/Rgba8.hpp"

// This section of code was made partially using generative AI. This choice was made to focus on learning the rendering pipeline.
struct Window {
    private:
        SDL_Window *window;
        SDL_Renderer *renderer;
        SDL_Texture *opaqueTexture;
        SDL_Texture *alphaTexture;

        int width;
        int height;
        bool open;
        static constexpr int alphaTileSize = 32;
        int alphaTileColumns;
        int alphaTileRows;
        std::vector<Rgba8> alphaScratchpad;
        std::vector<int> previousAlphaPixels;
        std::vector<std::uint8_t> dirtyAlphaTiles;
        std::vector<SDL_Rect> alphaUpdateRects;
        std::vector<std::size_t> previousRowRectIndices;
        std::vector<std::size_t> currentRowRectIndices;

    public:

        struct Scancode {
        enum : int {
            UNKNOWN = 0,

            A = 4,
            B = 5,
            C = 6,
            D = 7,
            E = 8,
            F = 9,
            G = 10,
            H = 11,
            I = 12,
            J = 13,
            K = 14,
            L = 15,
            M = 16,
            N = 17,
            O = 18,
            P = 19,
            Q = 20,
            R = 21,
            S = 22,
            T = 23,
            U = 24,
            V = 25,
            W = 26,
            X = 27,
            Y = 28,
            Z = 29,

            NUM1 = 30,
            NUM2 = 31,
            NUM3 = 32,
            NUM4 = 33,
            NUM5 = 34,
            NUM6 = 35,
            NUM7 = 36,
            NUM8 = 37,
            NUM9 = 38,
            NUM0 = 39,

            RETURN = 40,
            ESCAPE = 41,
            BACKSPACE = 42,
            TAB = 43,
            SPACE = 44,

            MINUS = 45,
            EQUALS = 46,
            LEFTBRACKET = 47,
            RIGHTBRACKET = 48,
            BACKSLASH = 49,
            NONUSHASH = 50,
            SEMICOLON = 51,
            APOSTROPHE = 52,
            GRAVE = 53, /**< Located in the top left corner (on both ANSI
                                    *   and ISO keyboards). Produces GRAVE ACCENT and
                                    *   TILDE in a US Windows layout and in US and UK
                                    *   Mac layouts on ANSI keyboards, GRAVE ACCENT
                                    *   and NOT SIGN in a UK Windows layout, SECTION
                                    *   SIGN and PLUS-MINUS SIGN in US and UK Mac
                                    *   layouts on ISO keyboards, SECTION SIGN and
                                    *   DEGREE SIGN in a Swiss German layout (Mac:
                                    *   only on ISO keyboards), CIRCUMFLEX ACCENT and
                                    *   DEGREE SIGN in a German layout (Mac: only on
                                    *   ISO keyboards), SUPERSCRIPT TWO and TILDE in a
                                    *   French Windows layout, COMMERCIAL AT and
                                    *   NUMBER SIGN in a French Mac layout on ISO
                                    *   keyboards, and LESS-THAN SIGN and GREATER-THAN
                                    *   SIGN in a Swiss German, German, or French Mac
                                    *   layout on ANSI keyboards.
                                    */
            COMMA = 54,
            PERIOD = 55,
            SLASH = 56,

            CAPSLOCK = 57,

            F1 = 58,
            F2 = 59,
            F3 = 60,
            F4 = 61,
            F5 = 62,
            F6 = 63,
            F7 = 64,
            F8 = 65,
            F9 = 66,
            F10 = 67,
            F11 = 68,
            F12 = 69,

            PRINTSCREEN = 70,
            SCROLLLOCK = 71,
            PAUSE = 72,
            INSERT = 73, /**< insert on PC, help on some Mac keyboards (but
                                        does send code 73, not 117) */
            HOME = 74,
            PAGEUP = 75,
            DELETE = 76,
            END = 77,
            PAGEDOWN = 78,
            RIGHT = 79,
            LEFT = 80,
            DOWN = 81,
            UP = 82,

            NUMLOCKCLEAR = 83, /**< num lock on PC, clear on Mac keyboards
                                            */
            KP_DIVIDE = 84,
            KP_MULTIPLY = 85,
            KP_MINUS = 86,
            KP_PLUS = 87,
            KP_ENTER = 88,
            KP_1 = 89,
            KP_2 = 90,
            KP_3 = 91,
            KP_4 = 92,
            KP_5 = 93,
            KP_6 = 94,
            KP_7 = 95,
            KP_8 = 96,
            KP_9 = 97,
            KP_0 = 98,
            KP_PERIOD = 99,

            NONUSBACKSLASH = 100, /**< This is the additional key that ISO
                                                *   keyboards have over ANSI ones,
                                                *   located between left shift and Z.
                                                *   Produces GRAVE ACCENT and TILDE in a
                                                *   US or UK Mac layout, REVERSE SOLIDUS
                                                *   (backslash) and VERTICAL LINE in a
                                                *   US or UK Windows layout, and
                                                *   LESS-THAN SIGN and GREATER-THAN SIGN
                                                *   in a Swiss German, German, or French
                                                *   layout. */
            APPLICATION = 101, /**< windows contextual menu, compose */
            POWER = 102, /**< The USB document says this is a status flag,
                                    *   not a physical key - but some Mac keyboards
                                    *   do have a power key. */
            KP_EQUALS = 103,
            F13 = 104,
            F14 = 105,
            F15 = 106,
            F16 = 107,
            F17 = 108,
            F18 = 109,
            F19 = 110,
            F20 = 111,
            F21 = 112,
            F22 = 113,
            F23 = 114,
            F24 = 115,
            EXECUTE = 116,
            HELP = 117,    /**< AL Integrated Help Center */
            MENU = 118,    /**< Menu (show menu) */
            SELECT = 119,
            STOP = 120,    /**< AC Stop */
            AGAIN = 121,   /**< AC Redo/Repeat */
            UNDO = 122,    /**< AC Undo */
            CUT = 123,     /**< AC Cut */
            COPY = 124,    /**< AC Copy */
            PASTE = 125,   /**< AC Paste */
            FIND = 126,    /**< AC Find */
            MUTE = 127,
            VOLUMEUP = 128,
            VOLUMEDOWN = 129,
        /* not sure whether there's a reason to enable these */
        /*     LOCKINGCAPSLOCK = 130,  */
        /*     LOCKINGNUMLOCK = 131, */
        /*     LOCKINGSCROLLLOCK = 132, */
            KP_COMMA = 133,
            KP_EQUALSAS400 = 134,

            INTERNATIONAL1 = 135, /**< used on Asian keyboards, see
                                                    footnotes in USB doc */
            INTERNATIONAL2 = 136,
            INTERNATIONAL3 = 137, /**< Yen */
            INTERNATIONAL4 = 138,
            INTERNATIONAL5 = 139,
            INTERNATIONAL6 = 140,
            INTERNATIONAL7 = 141,
            INTERNATIONAL8 = 142,
            INTERNATIONAL9 = 143,
            LANG1 = 144, /**< Hangul/English toggle */
            LANG2 = 145, /**< Hanja conversion */
            LANG3 = 146, /**< Katakana */
            LANG4 = 147, /**< Hiragana */
            LANG5 = 148, /**< Zenkaku/Hankaku */
            LANG6 = 149, /**< reserved */
            LANG7 = 150, /**< reserved */
            LANG8 = 151, /**< reserved */
            LANG9 = 152, /**< reserved */

            ALTERASE = 153,    /**< Erase-Eaze */
            SYSREQ = 154,
            CANCEL = 155,      /**< AC Cancel */
            CLEAR = 156,
            PRIOR = 157,
            RETURN2 = 158,
            SEPARATOR = 159,
            OUT = 160,
            OPER = 161,
            CLEARAGAIN = 162,
            CRSEL = 163,
            EXSEL = 164,

            KP_00 = 176,
            KP_000 = 177,
            THOUSANDSSEPARATOR = 178,
            DECIMALSEPARATOR = 179,
            CURRENCYUNIT = 180,
            CURRENCYSUBUNIT = 181,
            KP_LEFTPAREN = 182,
            KP_RIGHTPAREN = 183,
            KP_LEFTBRACE = 184,
            KP_RIGHTBRACE = 185,
            KP_TAB = 186,
            KP_BACKSPACE = 187,
            KP_A = 188,
            KP_B = 189,
            KP_C = 190,
            KP_D = 191,
            KP_E = 192,
            KP_F = 193,
            KP_XOR = 194,
            KP_POWER = 195,
            KP_PERCENT = 196,
            KP_LESS = 197,
            KP_GREATER = 198,
            KP_AMPERSAND = 199,
            KP_DBLAMPERSAND = 200,
            KP_VERTICALBAR = 201,
            KP_DBLVERTICALBAR = 202,
            KP_COLON = 203,
            KP_HASH = 204,
            KP_SPACE = 205,
            KP_AT = 206,
            KP_EXCLAM = 207,
            KP_MEMSTORE = 208,
            KP_MEMRECALL = 209,
            KP_MEMCLEAR = 210,
            KP_MEMADD = 211,
            KP_MEMSUBTRACT = 212,
            KP_MEMMULTIPLY = 213,
            KP_MEMDIVIDE = 214,
            KP_PLUSMINUS = 215,
            KP_CLEAR = 216,
            KP_CLEARENTRY = 217,
            KP_BINARY = 218,
            KP_OCTAL = 219,
            KP_DECIMAL = 220,
            KP_HEXADECIMAL = 221,

            LCTRL = 224,
            LSHIFT = 225,
            LALT = 226, /**< alt, option */
            LGUI = 227, /**< windows, command (apple), meta */
            RCTRL = 228,
            RSHIFT = 229,
            RALT = 230, /**< alt gr, option */
            RGUI = 231, /**< windows, command (apple), meta */

            MODE = 257,    /**< I'm not sure if this is really not covered
                                        *   by any of the above, but since there's a
                                        *   special SDL_KMOD_MODE for it I'm adding it here
                                        */

            /* @} *//* Usage page 0x07 */

            /**
             *  \name Usage page 0x0C
             *
             *  These values are mapped from usage page 0x0C (USB consumer page).
             *
             *  There are way more keys in the spec than we can represent in the
             *  current scancode range, so pick the ones that commonly come up in
             *  real world usage.
             */
            /* @{ */

            SLEEP = 258,                   /**< Sleep */
            WAKE = 259,                    /**< Wake */

            CHANNEL_INCREMENT = 260,       /**< Channel Increment */
            CHANNEL_DECREMENT = 261,       /**< Channel Decrement */

            MEDIA_PLAY = 262,          /**< Play */
            MEDIA_PAUSE = 263,         /**< Pause */
            MEDIA_RECORD = 264,        /**< Record */
            MEDIA_FAST_FORWARD = 265,  /**< Fast Forward */
            MEDIA_REWIND = 266,        /**< Rewind */
            MEDIA_NEXT_TRACK = 267,    /**< Next Track */
            MEDIA_PREVIOUS_TRACK = 268, /**< Previous Track */
            MEDIA_STOP = 269,          /**< Stop */
            MEDIA_EJECT = 270,         /**< Eject */
            MEDIA_PLAY_PAUSE = 271,    /**< Play / Pause */
            MEDIA_SELECT = 272,        /* Media Select */

            AC_NEW = 273,              /**< AC New */
            AC_OPEN = 274,             /**< AC Open */
            AC_CLOSE = 275,            /**< AC Close */
            AC_EXIT = 276,             /**< AC Exit */
            AC_SAVE = 277,             /**< AC Save */
            AC_PRINT = 278,            /**< AC Print */
            AC_PROPERTIES = 279,       /**< AC Properties */

            AC_SEARCH = 280,           /**< AC Search */
            AC_HOME = 281,             /**< AC Home */
            AC_BACK = 282,             /**< AC Back */
            AC_FORWARD = 283,          /**< AC Forward */
            AC_STOP = 284,             /**< AC Stop */
            AC_REFRESH = 285,          /**< AC Refresh */
            AC_BOOKMARKS = 286,        /**< AC Bookmarks */

            /* @} *//* Usage page 0x0C */


            /**
             *  \name Mobile keys
             *
             *  These are values that are often used on mobile phones.
             */
            /* @{ */

            SOFTLEFT = 287, /**< Usually situated below the display on phones and
                                            used as a multi-function feature key for selecting
                                            a software defined function shown on the bottom left
                                            of the display. */
            SOFTRIGHT = 288, /**< Usually situated below the display on phones and
                                            used as a multi-function feature key for selecting
                                            a software defined function shown on the bottom right
                                            of the display. */
            CALL = 289, /**< Used for accepting phone calls. */
            ENDCALL = 290, /**< Used for rejecting phone calls. */

            /* @} *//* Mobile keys */

            /* Add any other keys here. */

            RESERVED = 400,    /**< 400-500 reserved for dynamic keycodes */

            COUNT = 512 /**< not a key, just marks the number of scancodes for array bounds */
        };
        };
        using Scancodes = Scancode;

        struct EventType {
        enum : unsigned int {
            FIRST     = 0,     /**< Unused (do not remove) */

            /* Application events */
            QUIT           = 0x100, /**< User-requested quit */

            /* These application events have special meaning on iOS and Android, see README-ios.md and README-android.md for details */
            TERMINATING,      /**< The application is being terminated by the OS. This event must be handled in a callback set with SDL_AddEventWatch().
                                            Called on iOS in applicationWillTerminate()
                                            Called on Android in onDestroy()
                                        */
            LOW_MEMORY,       /**< The application is low on memory, free memory if possible. This event must be handled in a callback set with SDL_AddEventWatch().
                                            Called on iOS in applicationDidReceiveMemoryWarning()
                                            Called on Android in onTrimMemory()
                                        */
            WILL_ENTER_BACKGROUND, /**< The application is about to enter the background. This event must be handled in a callback set with SDL_AddEventWatch().
                                            Called on iOS in applicationWillResignActive()
                                            Called on Android in onPause()
                                        */
            DID_ENTER_BACKGROUND, /**< The application did enter the background and may not get CPU for some time. This event must be handled in a callback set with SDL_AddEventWatch().
                                            Called on iOS in applicationDidEnterBackground()
                                            Called on Android in onPause()
                                        */
            WILL_ENTER_FOREGROUND, /**< The application is about to enter the foreground. This event must be handled in a callback set with SDL_AddEventWatch().
                                            Called on iOS in applicationWillEnterForeground()
                                            Called on Android in onResume()
                                        */
            DID_ENTER_FOREGROUND, /**< The application is now interactive. This event must be handled in a callback set with SDL_AddEventWatch().
                                            Called on iOS in applicationDidBecomeActive()
                                            Called on Android in onResume()
                                        */

            LOCALE_CHANGED,  /**< The user's locale preferences have changed. */

            SYSTEM_THEME_CHANGED, /**< The system theme changed */

            /* Display events */
            /* 0x150 was SDL_DISPLAYEVENT, reserve the number for sdl2-compat */
            DISPLAY_ORIENTATION = 0x151,   /**< Display orientation has changed to data1 */
            DISPLAY_ADDED,                 /**< Display has been added to the system */
            DISPLAY_REMOVED,               /**< Display has been removed from the system */
            DISPLAY_MOVED,                 /**< Display has changed position */
            DISPLAY_DESKTOP_MODE_CHANGED,  /**< Display has changed desktop mode */
            DISPLAY_CURRENT_MODE_CHANGED,  /**< Display has changed current mode */
            DISPLAY_CONTENT_SCALE_CHANGED, /**< Display has changed content scale */
            DISPLAY_USABLE_BOUNDS_CHANGED, /**< Display has changed usable bounds */
            DISPLAY_FIRST = DISPLAY_ORIENTATION,
            DISPLAY_LAST = DISPLAY_USABLE_BOUNDS_CHANGED,

            /* Window events */
            /* 0x200 was SDL_WINDOWEVENT, reserve the number for sdl2-compat */
            /* 0x201 was SDL_SYSWMEVENT, reserve the number for sdl2-compat */
            WINDOW_SHOWN = 0x202,     /**< Window has been shown */
            WINDOW_HIDDEN,            /**< Window has been hidden */
            WINDOW_EXPOSED,           /**< Window has been exposed and should be redrawn, and can be redrawn directly from event watchers for this event.
                                                    data1 is 1 for live-resize expose events, 0 otherwise. */
            WINDOW_MOVED,             /**< Window has been moved to data1, data2 */
            WINDOW_RESIZED,           /**< Window has been resized to data1xdata2 */
            WINDOW_PIXEL_SIZE_CHANGED,/**< The pixel size of the window has changed to data1xdata2 */
            WINDOW_METAL_VIEW_RESIZED,/**< The pixel size of a Metal view associated with the window has changed */
            WINDOW_MINIMIZED,         /**< Window has been minimized */
            WINDOW_MAXIMIZED,         /**< Window has been maximized */
            WINDOW_RESTORED,          /**< Window has been restored to normal size and position */
            WINDOW_MOUSE_ENTER,       /**< Window has gained mouse focus */
            WINDOW_MOUSE_LEAVE,       /**< Window has lost mouse focus */
            WINDOW_FOCUS_GAINED,      /**< Window has gained keyboard focus */
            WINDOW_FOCUS_LOST,        /**< Window has lost keyboard focus */
            WINDOW_CLOSE_REQUESTED,   /**< The window manager requests that the window be closed */
            WINDOW_HIT_TEST,          /**< Window had a hit test that wasn't SDL_HITTEST_NORMAL */
            WINDOW_ICCPROF_CHANGED,   /**< The window's ICC profile has changed */
            WINDOW_DISPLAY_CHANGED,   /**< Window has been moved to display data1 */
            WINDOW_DISPLAY_SCALE_CHANGED, /**< Window display scale has been changed */
            WINDOW_SAFE_AREA_CHANGED, /**< The window safe area has been changed */
            WINDOW_OCCLUDED,          /**< The window has been occluded */
            WINDOW_ENTER_FULLSCREEN,  /**< The window has entered fullscreen mode */
            WINDOW_LEAVE_FULLSCREEN,  /**< The window has left fullscreen mode */
            WINDOW_DESTROYED,         /**< The window with the associated ID is being or has been destroyed. If this message is being handled
                                                    in an event watcher, the window handle is still valid and can still be used to retrieve any properties
                                                    associated with the window. Otherwise, the handle has already been destroyed and all resources
                                                    associated with it are invalid */
            WINDOW_HDR_STATE_CHANGED, /**< Window HDR properties have changed */
            WINDOW_SETTINGS_CHANGED,  /**< Window settings have changed (on visionOS) */
            WINDOW_FIRST = WINDOW_SHOWN,
            WINDOW_LAST = WINDOW_SETTINGS_CHANGED,

            /* Keyboard events */
            KEY_DOWN        = 0x300, /**< Key pressed */
            KEY_UP,                  /**< Key released */
            TEXT_EDITING,            /**< Keyboard text editing (composition) */
            TEXT_INPUT,              /**< Keyboard text input */
            KEYMAP_CHANGED,          /**< Keymap changed due to a system event such as an
                                                    input language or keyboard layout change. */
            KEYBOARD_ADDED,          /**< A new keyboard has been inserted into the system */
            KEYBOARD_REMOVED,        /**< A keyboard has been removed */
            TEXT_EDITING_CANDIDATES, /**< Keyboard text editing candidates */
            SCREEN_KEYBOARD_SHOWN,   /**< The on-screen keyboard has been shown */
            SCREEN_KEYBOARD_HIDDEN,  /**< The on-screen keyboard has been hidden */
            KEYBOARD_FIRST = KEY_DOWN,
            KEYBOARD_LAST = SCREEN_KEYBOARD_HIDDEN,

            /* Mouse events */
            MOUSE_MOTION    = 0x400, /**< Mouse moved */
            MOUSE_BUTTON_DOWN,       /**< Mouse button pressed */
            MOUSE_BUTTON_UP,         /**< Mouse button released */
            MOUSE_WHEEL,             /**< Mouse wheel motion */
            MOUSE_ADDED,             /**< A new mouse has been inserted into the system */
            MOUSE_REMOVED,           /**< A mouse has been removed */
            MOUSE_FIRST = MOUSE_MOTION,
            MOUSE_LAST = MOUSE_REMOVED,

            /* Joystick events */
            JOYSTICK_AXIS_MOTION  = 0x600, /**< Joystick axis motion */
            JOYSTICK_BALL_MOTION,          /**< Joystick trackball motion */
            JOYSTICK_HAT_MOTION,           /**< Joystick hat position change */
            JOYSTICK_BUTTON_DOWN,          /**< Joystick button pressed */
            JOYSTICK_BUTTON_UP,            /**< Joystick button released */
            JOYSTICK_ADDED,                /**< A new joystick has been inserted into the system */
            JOYSTICK_REMOVED,              /**< An opened joystick has been removed */
            JOYSTICK_BATTERY_UPDATED,      /**< Joystick battery level change */
            JOYSTICK_UPDATE_COMPLETE,      /**< Joystick update is complete */
            JOYSTICK_FIRST = JOYSTICK_AXIS_MOTION,
            JOYSTICK_LAST = JOYSTICK_UPDATE_COMPLETE,

            /* Gamepad events */
            GAMEPAD_AXIS_MOTION  = 0x650, /**< Gamepad axis motion */
            GAMEPAD_BUTTON_DOWN,          /**< Gamepad button pressed */
            GAMEPAD_BUTTON_UP,            /**< Gamepad button released */
            GAMEPAD_ADDED,                /**< A new gamepad has been inserted into the system */
            GAMEPAD_REMOVED,              /**< A gamepad has been removed */
            GAMEPAD_REMAPPED,             /**< The gamepad mapping was updated */
            GAMEPAD_TOUCHPAD_DOWN,        /**< Gamepad touchpad was touched */
            GAMEPAD_TOUCHPAD_MOTION,      /**< Gamepad touchpad finger was moved */
            GAMEPAD_TOUCHPAD_UP,          /**< Gamepad touchpad finger was lifted */
            GAMEPAD_SENSOR_UPDATE,        /**< Gamepad sensor was updated */
            GAMEPAD_UPDATE_COMPLETE,      /**< Gamepad update is complete */
            GAMEPAD_STEAM_HANDLE_UPDATED,  /**< Gamepad Steam handle has changed */
            GAMEPAD_CAPSENSE_TOUCH,       /**< Gamepad capsense was touched */
            GAMEPAD_CAPSENSE_RELEASE,     /**< Gamepad capsense was released */
            GAMEPAD_FIRST = GAMEPAD_AXIS_MOTION,
            GAMEPAD_LAST = GAMEPAD_CAPSENSE_RELEASE,

            /* Touch events */
            FINGER_DOWN      = 0x700,
            FINGER_UP,
            FINGER_MOTION,
            FINGER_CANCELED,
            FINGER_FIRST = FINGER_DOWN,
            FINGER_LAST = FINGER_CANCELED,

            /* Pinch events */
            PINCH_BEGIN      = 0x710,     /**< Pinch gesture started */
            PINCH_UPDATE,                 /**< Pinch gesture updated */
            PINCH_END,                    /**< Pinch gesture ended */
            PINCH_FIRST = PINCH_BEGIN,
            PINCH_LAST = PINCH_END,

            /* 0x800, 0x801, and 0x802 were the Gesture events from SDL2. Do not reuse these values! sdl2-compat needs them! */

            /* Clipboard events */
            CLIPBOARD_UPDATE = 0x900, /**< The clipboard changed */
            CLIPBOARD_FIRST = CLIPBOARD_UPDATE,
            CLIPBOARD_LAST = CLIPBOARD_UPDATE,

            /* Drag and drop events */
            DROP_FILE        = 0x1000, /**< The system requests a file open */
            DROP_TEXT,                 /**< text/plain drag-and-drop event */
            DROP_BEGIN,                /**< A new set of drops is beginning (NULL filename) */
            DROP_COMPLETE,             /**< Current set of drops is now complete (NULL filename) */
            DROP_POSITION,             /**< Position while moving over the window */
            DROP_FIRST = DROP_FILE,
            DROP_LAST = DROP_POSITION,

            /* Audio hotplug events */
            AUDIO_DEVICE_ADDED = 0x1100,  /**< A new audio device is available */
            AUDIO_DEVICE_REMOVED,         /**< An audio device has been removed. */
            AUDIO_DEVICE_FORMAT_CHANGED,  /**< An audio device's format has been changed by the system. */
            AUDIO_DEVICE_FIRST = AUDIO_DEVICE_ADDED,
            AUDIO_DEVICE_LAST = AUDIO_DEVICE_FORMAT_CHANGED,

            /* Sensor events */
            SENSOR_UPDATE = 0x1200,     /**< A sensor was updated */
            SENSOR_FIRST = SENSOR_UPDATE,
            SENSOR_LAST = SENSOR_UPDATE,

            /* Pressure-sensitive pen events */
            PEN_PROXIMITY_IN = 0x1300,  /**< Pressure-sensitive pen has become available */
            PEN_PROXIMITY_OUT,          /**< Pressure-sensitive pen has become unavailable */
            PEN_DOWN,                   /**< Pressure-sensitive pen touched drawing surface */
            PEN_UP,                     /**< Pressure-sensitive pen stopped touching drawing surface */
            PEN_BUTTON_DOWN,            /**< Pressure-sensitive pen button pressed */
            PEN_BUTTON_UP,              /**< Pressure-sensitive pen button released */
            PEN_MOTION,                 /**< Pressure-sensitive pen is moving on the tablet */
            PEN_AXIS,                   /**< Pressure-sensitive pen angle/pressure/etc changed */
            PEN_FIRST = PEN_PROXIMITY_IN,
            PEN_LAST = PEN_AXIS,

            /* Camera hotplug events */
            CAMERA_DEVICE_ADDED = 0x1400,  /**< A new camera device is available */
            CAMERA_DEVICE_REMOVED,         /**< A camera device has been removed. */
            CAMERA_DEVICE_APPROVED,        /**< A camera device has been approved for use by the user. */
            CAMERA_DEVICE_DENIED,          /**< A camera device has been denied for use by the user. */
            CAMERA_DEVICE_FIRST = CAMERA_DEVICE_ADDED,
            CAMERA_DEVICE_LAST = CAMERA_DEVICE_DENIED,

            /* Notification events */
            NOTIFICATION_ACTION_INVOKED = 0x1500, /**< A user response to a system notification was received. */
            NOTIFICATION_FIRST = NOTIFICATION_ACTION_INVOKED,
            NOTIFICATION_LAST = NOTIFICATION_ACTION_INVOKED,

            /* Render events */
            RENDER_TARGETS_RESET = 0x2000, /**< The render targets have been reset and their contents need to be updated */
            RENDER_DEVICE_RESET, /**< The device has been reset and all textures need to be recreated */
            RENDER_DEVICE_LOST, /**< The device has been lost and can't be recovered. */
            RENDER_FIRST = RENDER_TARGETS_RESET,
            RENDER_LAST = RENDER_DEVICE_LOST,

            /* Reserved events for private platforms */
            PRIVATE0 = 0x4000,
            PRIVATE1,
            PRIVATE2,
            PRIVATE3,

            /* Internal events */
            POLL_SENTINEL = 0x7F00, /**< Signals the end of an event poll cycle */

            /** Events USER through LAST are for your use,
             *  and should be allocated with SDL_RegisterEvents()
             */
            USER    = 0x8000,

            /**
             *  This last event is only for bounding internal arrays
             */
            LAST    = 0xFFFF,

            /* This just makes sure the enum is the size of Uint32 */
            ENUM_PADDING = 0x7FFFFFFF

        };
        };

        struct Key {
        enum : unsigned int {
            EXTENDED_MASK          = (1u << 29),
            SCANCODE_MASK          = (1u << 30),
            UNKNOWN                = 0x00000000u, /**< 0 */
            RETURN                 = 0x0000000du, /**< '\r' */
            ESCAPE                 = 0x0000001bu, /**< '\x1B' */
            BACKSPACE              = 0x00000008u, /**< '\b' */
            TAB                    = 0x00000009u, /**< '\t' */
            SPACE                  = 0x00000020u, /**< ' ' */
            EXCLAIM                = 0x00000021u, /**< '!' */
            DBLAPOSTROPHE          = 0x00000022u, /**< '"' */
            HASH                   = 0x00000023u, /**< '#' */
            DOLLAR                 = 0x00000024u, /**< '$' */
            PERCENT                = 0x00000025u, /**< '%' */
            AMPERSAND              = 0x00000026u, /**< '&' */
            APOSTROPHE             = 0x00000027u, /**< '\'' */
            LEFTPAREN              = 0x00000028u, /**< '(' */
            RIGHTPAREN             = 0x00000029u, /**< ')' */
            ASTERISK               = 0x0000002au, /**< '*' */
            PLUS                   = 0x0000002bu, /**< '+' */
            COMMA                  = 0x0000002cu, /**< ',' */
            MINUS                  = 0x0000002du, /**< '-' */
            PERIOD                 = 0x0000002eu, /**< '.' */
            SLASH                  = 0x0000002fu, /**< '/' */
            NUM0                   = 0x00000030u, /**< '0' */
            NUM1                   = 0x00000031u, /**< '1' */
            NUM2                   = 0x00000032u, /**< '2' */
            NUM3                   = 0x00000033u, /**< '3' */
            NUM4                   = 0x00000034u, /**< '4' */
            NUM5                   = 0x00000035u, /**< '5' */
            NUM6                   = 0x00000036u, /**< '6' */
            NUM7                   = 0x00000037u, /**< '7' */
            NUM8                   = 0x00000038u, /**< '8' */
            NUM9                   = 0x00000039u, /**< '9' */
            COLON                  = 0x0000003au, /**< ':' */
            SEMICOLON              = 0x0000003bu, /**< ';' */
            LESS                   = 0x0000003cu, /**< '<' */
            EQUALS                 = 0x0000003du, /**< '=' */
            GREATER                = 0x0000003eu, /**< '>' */
            QUESTION               = 0x0000003fu, /**< '?' */
            AT                     = 0x00000040u, /**< '@' */
            LEFTBRACKET            = 0x0000005bu, /**< '[' */
            BACKSLASH              = 0x0000005cu, /**< '\\' */
            RIGHTBRACKET           = 0x0000005du, /**< ']' */
            CARET                  = 0x0000005eu, /**< '^' */
            UNDERSCORE             = 0x0000005fu, /**< '_' */
            GRAVE                  = 0x00000060u, /**< '`' */
            A                      = 0x00000061u, /**< 'a' */
            B                      = 0x00000062u, /**< 'b' */
            C                      = 0x00000063u, /**< 'c' */
            D                      = 0x00000064u, /**< 'd' */
            E                      = 0x00000065u, /**< 'e' */
            F                      = 0x00000066u, /**< 'f' */
            G                      = 0x00000067u, /**< 'g' */
            H                      = 0x00000068u, /**< 'h' */
            I                      = 0x00000069u, /**< 'i' */
            J                      = 0x0000006au, /**< 'j' */
            K                      = 0x0000006bu, /**< 'k' */
            L                      = 0x0000006cu, /**< 'l' */
            M                      = 0x0000006du, /**< 'm' */
            N                      = 0x0000006eu, /**< 'n' */
            O                      = 0x0000006fu, /**< 'o' */
            P                      = 0x00000070u, /**< 'p' */
            Q                      = 0x00000071u, /**< 'q' */
            R                      = 0x00000072u, /**< 'r' */
            S                      = 0x00000073u, /**< 's' */
            T                      = 0x00000074u, /**< 't' */
            U                      = 0x00000075u, /**< 'u' */
            V                      = 0x00000076u, /**< 'v' */
            W                      = 0x00000077u, /**< 'w' */
            X                      = 0x00000078u, /**< 'x' */
            Y                      = 0x00000079u, /**< 'y' */
            Z                      = 0x0000007au, /**< 'z' */
            LEFTBRACE              = 0x0000007bu, /**< '{' */
            PIPE                   = 0x0000007cu, /**< '|' */
            RIGHTBRACE             = 0x0000007du, /**< '}' */
            TILDE                  = 0x0000007eu, /**< '~' */
            DELETE                 = 0x0000007fu, /**< '\x7F' */
            PLUSMINUS              = 0x000000b1u, /**< '\xB1' */
            CAPSLOCK               = 0x40000039u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CAPSLOCK) */
            F1                     = 0x4000003au, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F1) */
            F2                     = 0x4000003bu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F2) */
            F3                     = 0x4000003cu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F3) */
            F4                     = 0x4000003du, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F4) */
            F5                     = 0x4000003eu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F5) */
            F6                     = 0x4000003fu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F6) */
            F7                     = 0x40000040u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F7) */
            F8                     = 0x40000041u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F8) */
            F9                     = 0x40000042u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F9) */
            F10                    = 0x40000043u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F10) */
            F11                    = 0x40000044u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F11) */
            F12                    = 0x40000045u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F12) */
            PRINTSCREEN            = 0x40000046u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_PRINTSCREEN) */
            SCROLLLOCK             = 0x40000047u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_SCROLLLOCK) */
            PAUSE                  = 0x40000048u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_PAUSE) */
            INSERT                 = 0x40000049u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_INSERT) */
            HOME                   = 0x4000004au, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_HOME) */
            PAGEUP                 = 0x4000004bu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_PAGEUP) */
            END                    = 0x4000004du, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_END) */
            PAGEDOWN               = 0x4000004eu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_PAGEDOWN) */
            RIGHT                  = 0x4000004fu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_RIGHT) */
            LEFT                   = 0x40000050u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_LEFT) */
            DOWN                   = 0x40000051u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_DOWN) */
            UP                     = 0x40000052u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_UP) */
            NUMLOCKCLEAR           = 0x40000053u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_NUMLOCKCLEAR) */
            KP_DIVIDE              = 0x40000054u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_DIVIDE) */
            KP_MULTIPLY            = 0x40000055u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MULTIPLY) */
            KP_MINUS               = 0x40000056u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MINUS) */
            KP_PLUS                = 0x40000057u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_PLUS) */
            KP_ENTER               = 0x40000058u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_ENTER) */
            KP_1                   = 0x40000059u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_1) */
            KP_2                   = 0x4000005au, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_2) */
            KP_3                   = 0x4000005bu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_3) */
            KP_4                   = 0x4000005cu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_4) */
            KP_5                   = 0x4000005du, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_5) */
            KP_6                   = 0x4000005eu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_6) */
            KP_7                   = 0x4000005fu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_7) */
            KP_8                   = 0x40000060u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_8) */
            KP_9                   = 0x40000061u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_9) */
            KP_0                   = 0x40000062u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_0) */
            KP_PERIOD              = 0x40000063u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_PERIOD) */
            APPLICATION            = 0x40000065u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_APPLICATION) */
            POWER                  = 0x40000066u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_POWER) */
            KP_EQUALS              = 0x40000067u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_EQUALS) */
            F13                    = 0x40000068u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F13) */
            F14                    = 0x40000069u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F14) */
            F15                    = 0x4000006au, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F15) */
            F16                    = 0x4000006bu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F16) */
            F17                    = 0x4000006cu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F17) */
            F18                    = 0x4000006du, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F18) */
            F19                    = 0x4000006eu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F19) */
            F20                    = 0x4000006fu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F20) */
            F21                    = 0x40000070u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F21) */
            F22                    = 0x40000071u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F22) */
            F23                    = 0x40000072u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F23) */
            F24                    = 0x40000073u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_F24) */
            EXECUTE                = 0x40000074u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_EXECUTE) */
            HELP                   = 0x40000075u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_HELP) */
            MENU                   = 0x40000076u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MENU) */
            SELECT                 = 0x40000077u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_SELECT) */
            STOP                   = 0x40000078u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_STOP) */
            AGAIN                  = 0x40000079u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AGAIN) */
            UNDO                   = 0x4000007au, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_UNDO) */
            CUT                    = 0x4000007bu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CUT) */
            COPY                   = 0x4000007cu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_COPY) */
            PASTE                  = 0x4000007du, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_PASTE) */
            FIND                   = 0x4000007eu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_FIND) */
            MUTE                   = 0x4000007fu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MUTE) */
            VOLUMEUP               = 0x40000080u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_VOLUMEUP) */
            VOLUMEDOWN             = 0x40000081u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_VOLUMEDOWN) */
            KP_COMMA               = 0x40000085u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_COMMA) */
            KP_EQUALSAS400         = 0x40000086u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_EQUALSAS400) */
            ALTERASE               = 0x40000099u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_ALTERASE) */
            SYSREQ                 = 0x4000009au, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_SYSREQ) */
            CANCEL                 = 0x4000009bu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CANCEL) */
            CLEAR                  = 0x4000009cu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CLEAR) */
            PRIOR                  = 0x4000009du, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_PRIOR) */
            RETURN2                = 0x4000009eu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_RETURN2) */
            SEPARATOR              = 0x4000009fu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_SEPARATOR) */
            OUT                    = 0x400000a0u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_OUT) */
            OPER                   = 0x400000a1u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_OPER) */
            CLEARAGAIN             = 0x400000a2u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CLEARAGAIN) */
            CRSEL                  = 0x400000a3u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CRSEL) */
            EXSEL                  = 0x400000a4u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_EXSEL) */
            KP_00                  = 0x400000b0u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_00) */
            KP_000                 = 0x400000b1u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_000) */
            THOUSANDSSEPARATOR     = 0x400000b2u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_THOUSANDSSEPARATOR) */
            DECIMALSEPARATOR       = 0x400000b3u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_DECIMALSEPARATOR) */
            CURRENCYUNIT           = 0x400000b4u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CURRENCYUNIT) */
            CURRENCYSUBUNIT        = 0x400000b5u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CURRENCYSUBUNIT) */
            KP_LEFTPAREN           = 0x400000b6u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_LEFTPAREN) */
            KP_RIGHTPAREN          = 0x400000b7u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_RIGHTPAREN) */
            KP_LEFTBRACE           = 0x400000b8u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_LEFTBRACE) */
            KP_RIGHTBRACE          = 0x400000b9u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_RIGHTBRACE) */
            KP_TAB                 = 0x400000bau, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_TAB) */
            KP_BACKSPACE           = 0x400000bbu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_BACKSPACE) */
            KP_A                   = 0x400000bcu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_A) */
            KP_B                   = 0x400000bdu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_B) */
            KP_C                   = 0x400000beu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_C) */
            KP_D                   = 0x400000bfu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_D) */
            KP_E                   = 0x400000c0u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_E) */
            KP_F                   = 0x400000c1u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_F) */
            KP_XOR                 = 0x400000c2u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_XOR) */
            KP_POWER               = 0x400000c3u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_POWER) */
            KP_PERCENT             = 0x400000c4u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_PERCENT) */
            KP_LESS                = 0x400000c5u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_LESS) */
            KP_GREATER             = 0x400000c6u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_GREATER) */
            KP_AMPERSAND           = 0x400000c7u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_AMPERSAND) */
            KP_DBLAMPERSAND        = 0x400000c8u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_DBLAMPERSAND) */
            KP_VERTICALBAR         = 0x400000c9u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_VERTICALBAR) */
            KP_DBLVERTICALBAR      = 0x400000cau, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_DBLVERTICALBAR) */
            KP_COLON               = 0x400000cbu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_COLON) */
            KP_HASH                = 0x400000ccu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_HASH) */
            KP_SPACE               = 0x400000cdu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_SPACE) */
            KP_AT                  = 0x400000ceu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_AT) */
            KP_EXCLAM              = 0x400000cfu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_EXCLAM) */
            KP_MEMSTORE            = 0x400000d0u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MEMSTORE) */
            KP_MEMRECALL           = 0x400000d1u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MEMRECALL) */
            KP_MEMCLEAR            = 0x400000d2u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MEMCLEAR) */
            KP_MEMADD              = 0x400000d3u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MEMADD) */
            KP_MEMSUBTRACT         = 0x400000d4u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MEMSUBTRACT) */
            KP_MEMMULTIPLY         = 0x400000d5u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MEMMULTIPLY) */
            KP_MEMDIVIDE           = 0x400000d6u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_MEMDIVIDE) */
            KP_PLUSMINUS           = 0x400000d7u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_PLUSMINUS) */
            KP_CLEAR               = 0x400000d8u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_CLEAR) */
            KP_CLEARENTRY          = 0x400000d9u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_CLEARENTRY) */
            KP_BINARY              = 0x400000dau, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_BINARY) */
            KP_OCTAL               = 0x400000dbu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_OCTAL) */
            KP_DECIMAL             = 0x400000dcu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_DECIMAL) */
            KP_HEXADECIMAL         = 0x400000ddu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_KP_HEXADECIMAL) */
            LCTRL                  = 0x400000e0u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_LCTRL) */
            LSHIFT                 = 0x400000e1u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_LSHIFT) */
            LALT                   = 0x400000e2u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_LALT) */
            LGUI                   = 0x400000e3u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_LGUI) */
            RCTRL                  = 0x400000e4u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_RCTRL) */
            RSHIFT                 = 0x400000e5u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_RSHIFT) */
            RALT                   = 0x400000e6u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_RALT) */
            RGUI                   = 0x400000e7u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_RGUI) */
            MODE                   = 0x40000101u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MODE) */
            SLEEP                  = 0x40000102u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_SLEEP) */
            WAKE                   = 0x40000103u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_WAKE) */
            CHANNEL_INCREMENT      = 0x40000104u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CHANNEL_INCREMENT) */
            CHANNEL_DECREMENT      = 0x40000105u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CHANNEL_DECREMENT) */
            MEDIA_PLAY             = 0x40000106u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_PLAY) */
            MEDIA_PAUSE            = 0x40000107u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_PAUSE) */
            MEDIA_RECORD           = 0x40000108u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_RECORD) */
            MEDIA_FAST_FORWARD     = 0x40000109u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_FAST_FORWARD) */
            MEDIA_REWIND           = 0x4000010au, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_REWIND) */
            MEDIA_NEXT_TRACK       = 0x4000010bu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_NEXT_TRACK) */
            MEDIA_PREVIOUS_TRACK   = 0x4000010cu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_PREVIOUS_TRACK) */
            MEDIA_STOP             = 0x4000010du, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_STOP) */
            MEDIA_EJECT            = 0x4000010eu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_EJECT) */
            MEDIA_PLAY_PAUSE       = 0x4000010fu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_PLAY_PAUSE) */
            MEDIA_SELECT           = 0x40000110u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_MEDIA_SELECT) */
            AC_NEW                 = 0x40000111u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_NEW) */
            AC_OPEN                = 0x40000112u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_OPEN) */
            AC_CLOSE               = 0x40000113u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_CLOSE) */
            AC_EXIT                = 0x40000114u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_EXIT) */
            AC_SAVE                = 0x40000115u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_SAVE) */
            AC_PRINT               = 0x40000116u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_PRINT) */
            AC_PROPERTIES          = 0x40000117u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_PROPERTIES) */
            AC_SEARCH              = 0x40000118u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_SEARCH) */
            AC_HOME                = 0x40000119u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_HOME) */
            AC_BACK                = 0x4000011au, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_BACK) */
            AC_FORWARD             = 0x4000011bu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_FORWARD) */
            AC_STOP                = 0x4000011cu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_STOP) */
            AC_REFRESH             = 0x4000011du, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_REFRESH) */
            AC_BOOKMARKS           = 0x4000011eu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_AC_BOOKMARKS) */
            SOFTLEFT               = 0x4000011fu, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_SOFTLEFT) */
            SOFTRIGHT              = 0x40000120u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_SOFTRIGHT) */
            CALL                   = 0x40000121u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_CALL) */
            ENDCALL                = 0x40000122u, /**< SDL_SCANCODE_TO_KEYCODE(SDL_SCANCODE_ENDCALL) */
            LEFT_TAB               = 0x20000001u, /**< Extended key Left Tab */
            LEVEL5_SHIFT           = 0x20000002u, /**< Extended key Level 5 Shift */
            MULTI_KEY_COMPOSE      = 0x20000003u, /**< Extended key Multi-key Compose */
            LMETA                  = 0x20000004u, /**< Extended key Left Meta */
            RMETA                  = 0x20000005u, /**< Extended key Right Meta */
            LHYPER                 = 0x20000006u, /**< Extended key Left Hyper */
            RHYPER                 = 0x20000007u /**< Extended key Right Hyper */
        };
        };

    
        using Event = SDL_Event;
        static constexpr auto PollEvent = SDL_PollEvent;
        static constexpr auto PumpEvents = SDL_PumpEvents;

        Window(
            const int w,
            const int h,
            const std::string &title
        ) :
            window(nullptr),
            renderer(nullptr),
            opaqueTexture(nullptr),
            alphaTexture(nullptr),
            width(w),
            height(h),
            open(false),
            alphaTileColumns(0),
            alphaTileRows(0),
            alphaScratchpad(),
            previousAlphaPixels(),
            dirtyAlphaTiles(),
            alphaUpdateRects(),
            previousRowRectIndices(),
            currentRowRectIndices()
        {
            if (width <= 0 || height <= 0) {
                Logging::fatal(false, "Bad window size");
                throw std::invalid_argument(
                    "Window dimensions must be positive."
                );
            }

            alphaScratchpad.resize(
                static_cast<std::size_t>(width) * height,
                Rgba8{0, 0, 0, 0}
            );
            previousAlphaPixels.reserve(static_cast<std::size_t>(width) * height);
            alphaTileColumns = (width + alphaTileSize - 1) / alphaTileSize;
            alphaTileRows = (height + alphaTileSize - 1) / alphaTileSize;
            dirtyAlphaTiles.resize(static_cast<std::size_t>(alphaTileColumns) * alphaTileRows, 0);
            alphaUpdateRects.reserve(static_cast<std::size_t>(alphaTileColumns) * alphaTileRows);
            previousRowRectIndices.reserve(alphaTileColumns);
            currentRowRectIndices.reserve(alphaTileColumns);

            if (!SDL_Init(SDL_INIT_VIDEO)) {
                Logging::fatal(false, "SDL init failed");
                throw std::runtime_error(
                    std::string("SDL_Init failed: ")
                    + SDL_GetError()
                );
            }

            if (!SDL_CreateWindowAndRenderer(
                title.c_str(),
                width,
                height,
                SDL_WINDOW_RESIZABLE,
                &window,
                &renderer
            )) {
                Logging::fatal(false, "Window create failed");
                const std::string error =
                    std::string("Window creation failed: ")
                    + SDL_GetError();

                SDL_Quit();
                throw std::runtime_error(error);
            }

            opaqueTexture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_STREAMING,
                width,
                height
            );

            alphaTexture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_STREAMING,
                width,
                height
            );

            if (opaqueTexture == nullptr) {
                Logging::fatal(false, "Opaque exture create failed");
                const std::string error =
                    std::string("Opaque texture creation failed: ")
                    + SDL_GetError();

                if (alphaTexture != nullptr) {
                    SDL_DestroyTexture(alphaTexture);
                }
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();

                alphaTexture = nullptr;
                renderer = nullptr;
                window = nullptr;

                throw std::runtime_error(error);
            }

            if (alphaTexture == nullptr) {
                Logging::fatal(false, "Alpha texture create failed");
                const std::string error =
                    std::string("Alpha texture creation failed: ")
                    + SDL_GetError();

                SDL_DestroyTexture(opaqueTexture);
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();

                opaqueTexture = nullptr;
                renderer = nullptr;
                window = nullptr;

                throw std::runtime_error(error);
            }

            if (!SDL_SetTextureBlendMode(alphaTexture, SDL_BLENDMODE_BLEND)) {
                Logging::fatal(false, "Alpha texture blend mode failed");
                const std::string error =
                    std::string("Setting alpha texture blend mode failed: ")
                    + SDL_GetError();

                SDL_DestroyTexture(alphaTexture);
                SDL_DestroyTexture(opaqueTexture);
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();

                alphaTexture = nullptr;
                opaqueTexture = nullptr;
                renderer = nullptr;
                window = nullptr;

                throw std::runtime_error(error);
            }

            if (!SDL_SetTextureScaleMode(
                opaqueTexture,
                SDL_SCALEMODE_NEAREST
            )) {
                Logging::fatal(false, "Opaque texture scale failed");
                const std::string error =
                    std::string("Setting opaque texture scale mode failed: ")
                    + SDL_GetError();

                SDL_DestroyTexture(alphaTexture);
                SDL_DestroyTexture(opaqueTexture);
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();

                alphaTexture = nullptr;
                opaqueTexture = nullptr;
                renderer = nullptr;
                window = nullptr;

                throw std::runtime_error(error);
            }

            if (!SDL_SetTextureScaleMode(
                alphaTexture,
                SDL_SCALEMODE_NEAREST
            )) {
                Logging::fatal(false, "Alpha texture scale failed");
                const std::string error =
                    std::string("Setting alpha texture scale mode failed: ")
                    + SDL_GetError();

                SDL_DestroyTexture(alphaTexture);
                SDL_DestroyTexture(opaqueTexture);
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();

                alphaTexture = nullptr;
                opaqueTexture = nullptr;
                renderer = nullptr;
                window = nullptr;

                throw std::runtime_error(error);
            }

            if (!SDL_UpdateTexture(
                alphaTexture,
                nullptr,
                alphaScratchpad.data(),
                width * static_cast<int>(sizeof(Rgba8))
            )) {
                Logging::fatal(false, "Alpha texture initialization failed");
                const std::string error =
                    std::string("Initializing alpha texture failed: ")
                    + SDL_GetError();

                SDL_DestroyTexture(alphaTexture);
                SDL_DestroyTexture(opaqueTexture);
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();

                alphaTexture = nullptr;
                opaqueTexture = nullptr;
                renderer = nullptr;
                window = nullptr;

                throw std::runtime_error(error);
            }

            open = true;
        }

        void resizeTextures(const int w, const int h) {
            if (w <= 0 || h <= 0) {
                Logging::fatal(false, "Bad texture size");
                throw std::invalid_argument(
                    "Texture dimensions must be positive."
                );
            }

            std::vector<Rgba8> resizedAlphaScratchpad(
                static_cast<std::size_t>(w) * h,
                Rgba8{0, 0, 0, 0}
            );
            const int resizedAlphaTileColumns =
                (w + alphaTileSize - 1) / alphaTileSize;
            const int resizedAlphaTileRows =
                (h + alphaTileSize - 1) / alphaTileSize;
            std::vector<std::uint8_t> resizedDirtyAlphaTiles(
                static_cast<std::size_t>(resizedAlphaTileColumns)
                    * resizedAlphaTileRows,
                1
            );

            SDL_Texture *resizedOpaqueTexture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_STREAMING,
                w,
                h
            );
            if (resizedOpaqueTexture == nullptr) {
                Logging::fatal(false, "Opaque texture resize failed");
                throw std::runtime_error(
                    std::string("Opaque texture resize failed: ")
                    + SDL_GetError()
                );
            }

            SDL_Texture *resizedAlphaTexture = SDL_CreateTexture(
                renderer,
                SDL_PIXELFORMAT_RGBA32,
                SDL_TEXTUREACCESS_STREAMING,
                w,
                h
            );
            if (resizedAlphaTexture == nullptr) {
                const std::string error =
                    std::string("Alpha texture resize failed: ")
                    + SDL_GetError();
                SDL_DestroyTexture(resizedOpaqueTexture);
                Logging::fatal(false, "Alpha texture resize failed");
                throw std::runtime_error(error);
            }

            if (
                !SDL_SetTextureBlendMode(
                    resizedAlphaTexture,
                    SDL_BLENDMODE_BLEND
                )
                || !SDL_SetTextureScaleMode(
                    resizedOpaqueTexture,
                    SDL_SCALEMODE_NEAREST
                )
                || !SDL_SetTextureScaleMode(
                    resizedAlphaTexture,
                    SDL_SCALEMODE_NEAREST
                )
                || !SDL_UpdateTexture(
                    resizedAlphaTexture,
                    nullptr,
                    resizedAlphaScratchpad.data(),
                    w * static_cast<int>(sizeof(Rgba8))
                )
            ) {
                const std::string error =
                    std::string("Configuring resized textures failed: ")
                    + SDL_GetError();
                SDL_DestroyTexture(resizedAlphaTexture);
                SDL_DestroyTexture(resizedOpaqueTexture);
                Logging::fatal(false, "Resized texture configuration failed");
                throw std::runtime_error(error);
            }

            SDL_DestroyTexture(alphaTexture);
            SDL_DestroyTexture(opaqueTexture);
            opaqueTexture = resizedOpaqueTexture;
            alphaTexture = resizedAlphaTexture;
            width = w;
            height = h;
            alphaScratchpad.swap(resizedAlphaScratchpad);
            previousAlphaPixels.clear();
            alphaTileColumns = resizedAlphaTileColumns;
            alphaTileRows = resizedAlphaTileRows;
            dirtyAlphaTiles.swap(resizedDirtyAlphaTiles);
            alphaUpdateRects.clear();
            previousRowRectIndices.clear();
            currentRowRectIndices.clear();
        }

        ~Window() {
            if (opaqueTexture != nullptr) {
                SDL_DestroyTexture(opaqueTexture);
            }

            if (alphaTexture != nullptr) {
                SDL_DestroyTexture(alphaTexture);
            }

            if (renderer != nullptr) {
                SDL_DestroyRenderer(renderer);
            }

            if (window != nullptr) {
                SDL_DestroyWindow(window);
            }

            SDL_Quit();
        }

        Window(const Window &) = delete;
        Window &operator=(const Window &) = delete;

        bool isOpen() const {
            return open;
        }

        int getWidth() const {
            return width;
        }

        int getHeight() const {
            return height;
        }

        void pollEvents() {
            SDL_Event event;

            while (SDL_PollEvent(&event)) {
                if (event.type == EventType::QUIT) {
                    open = false;
                }

                if (
                    event.type == EventType::KEY_DOWN
                    && event.key.key == Key::ESCAPE
                ) {
                    open = false;
                }
            }
        }

        void close() {
            open = false;
        }

        void present(const FrameBuffer &frameBuffer) {
            if (
                frameBuffer.width() != width
                || frameBuffer.height() != height
            ) {
                Logging::fatal(false, "Frame size mismatch");
                throw std::invalid_argument(
                    "Framebuffer dimensions must match the window texture."
                );
            }

            if (!SDL_RenderClear(renderer)) {
                Logging::fatal(false, "SDL clear failed");
                throw std::runtime_error(
                    std::string("SDL_RenderClear failed: ") + SDL_GetError()
                );
            }

            const auto &colors = frameBuffer.colorBufferPtr();
            if (!SDL_UpdateTexture(
                opaqueTexture,
                nullptr,
                colors->data(),
                width * static_cast<int>(sizeof(Rgba8))
            )) {
                Logging::fatal(false, "SDL opaque update failed");
                throw std::runtime_error(
                    std::string("SDL_UpdateTexture failed (opaque): ") + SDL_GetError()
                );
            }

            if (!SDL_RenderTexture(renderer, opaqueTexture, nullptr, nullptr)) {
                Logging::fatal(false, "SDL opaque render failed");
                throw std::runtime_error(
                    std::string("SDL_RenderTexture failed (opaque): ") + SDL_GetError()
                );
            }

            alphaUpdateRects.clear();
            previousRowRectIndices.clear();
            currentRowRectIndices.clear();

            auto markAlphaTile = [&](const int pixelIndex) {
                const int x = pixelIndex % width;
                const int y = pixelIndex / width;
                const std::size_t tileIndex =
                    static_cast<std::size_t>(y / alphaTileSize) * alphaTileColumns
                    + x / alphaTileSize;
                dirtyAlphaTiles[tileIndex] = 1;
            };

            for (const int pixelIndex : previousAlphaPixels) {
                alphaScratchpad[pixelIndex] = Rgba8{0, 0, 0, 0};
                markAlphaTile(pixelIndex);
            }

            const std::size_t activePixelCount = frameBuffer.ppll_.activePixelCount();
            for (std::size_t activeIndex = 0; activeIndex < activePixelCount; ++activeIndex) {
                const int index = frameBuffer.ppll_.activePixel(activeIndex);
                markAlphaTile(index);

                const auto& list = frameBuffer.ppll_.alphaBuffer_[index];
                auto current = list.begin();
                Rgba8 src = current->color;
                ++current;

                while (current != list.end()) {
                    const Rgba8 next = current->color;
                    const float srcA = next.a / 255.0f;
                    const float dstA = src.a / 255.0f;
                    const float outA = srcA + dstA * (1.0f - srcA);

                    if (outA > 0.0f) {
                        const float outR = (next.r * srcA + src.r * dstA * (1.0f - srcA)) / outA;
                        const float outG = (next.g * srcA + src.g * dstA * (1.0f - srcA)) / outA;
                        const float outB = (next.b * srcA + src.b * dstA * (1.0f - srcA)) / outA;

                        src = Rgba8(
                            static_cast<uint8_t>(outR),
                            static_cast<uint8_t>(outG),
                            static_cast<uint8_t>(outB),
                            static_cast<uint8_t>(outA * 255.0f)
                        );
                    } else {
                        src = Rgba8{0, 0, 0, 0};
                    }
                    ++current;
                }

                alphaScratchpad[index] = src;
            }

            for (int tileY = 0; tileY < alphaTileRows; ++tileY) {
                currentRowRectIndices.clear();
                const int pixelY = tileY * alphaTileSize;
                const int rectHeight = std::min(alphaTileSize, height - pixelY);
                int tileX = 0;

                while (tileX < alphaTileColumns) {
                    const std::size_t tileIndex =
                        static_cast<std::size_t>(tileY) * alphaTileColumns + tileX;
                    if (dirtyAlphaTiles[tileIndex] == 0) {
                        ++tileX;
                        continue;
                    }

                    const int runStart = tileX;
                    do {
                        ++tileX;
                    } while (
                        tileX < alphaTileColumns
                        && dirtyAlphaTiles[static_cast<std::size_t>(tileY) * alphaTileColumns + tileX] != 0
                    );

                    const int pixelX = runStart * alphaTileSize;
                    const int rectWidth = std::min(
                        tileX * alphaTileSize,
                        width
                    ) - pixelX;

                    std::size_t rectIndex = alphaUpdateRects.size();
                    for (const std::size_t previousRectIndex : previousRowRectIndices) {
                        const SDL_Rect& previousRect = alphaUpdateRects[previousRectIndex];
                        if (
                            previousRect.x == pixelX
                            && previousRect.w == rectWidth
                            && previousRect.y + previousRect.h == pixelY
                        ) {
                            rectIndex = previousRectIndex;
                            alphaUpdateRects[rectIndex].h += rectHeight;
                            break;
                        }
                    }

                    if (rectIndex == alphaUpdateRects.size()) {
                        alphaUpdateRects.push_back(SDL_Rect{
                            pixelX,
                            pixelY,
                            rectWidth,
                            rectHeight
                        });
                    }
                    currentRowRectIndices.push_back(rectIndex);
                }

                previousRowRectIndices.swap(currentRowRectIndices);
            }

            for (const SDL_Rect& rect : alphaUpdateRects) {
                const int pixelIndex = rect.y * width + rect.x;
                if (!SDL_UpdateTexture(
                    alphaTexture,
                    &rect,
                    alphaScratchpad.data() + pixelIndex,
                    width * static_cast<int>(sizeof(Rgba8))
                )) {
                    Logging::fatal(false, "SDL alpha update failed");
                    throw std::runtime_error(
                        std::string("SDL_UpdateTexture failed (alpha): ") + SDL_GetError()
                    );
                }
            }

            previousAlphaPixels.clear();
            for (std::size_t i = 0; i < activePixelCount; ++i) {
                previousAlphaPixels.push_back(frameBuffer.ppll_.activePixel(i));
            }

            std::fill(dirtyAlphaTiles.begin(), dirtyAlphaTiles.end(), 0);

            if (activePixelCount > 0 && !SDL_RenderTexture(renderer, alphaTexture, nullptr, nullptr)) {
                Logging::fatal(false, "SDL alpha render failed");
                throw std::runtime_error(
                    std::string("SDL_RenderTexture failed (alpha): ") + SDL_GetError()
                );
            }

            SDL_RenderPresent(renderer);
        }


        bool getWindowRelativeMouseMode() {
            return SDL_GetWindowRelativeMouseMode(window);
        }

        void setWindowRelativeMouseMode(bool enabled) {
            if (!SDL_SetWindowRelativeMouseMode(window, enabled)) {
                Logging::warn(false, "SDL mouse mode failed");
            }
        }

        bool getWindowFullscreen() {
            return SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN;
        }

        void setWindowFullscreen(bool enabled) {
            if (!SDL_SetWindowFullscreen(window, enabled)) {
                Logging::warn(false, "SDL mouse mode failed");
            }
        }

        static const bool* keystate() {
            return SDL_GetKeyboardState(NULL);
        }

        static const float mousePosition() {
            float x, y;
            SDL_GetMouseState(&x, &y);
            return x, y;
        }

        static const bool mouseDown() {
            return SDL_GetMouseState(NULL, NULL) & SDL_BUTTON_MASK(SDL_BUTTON_LEFT);
        }
};

#endif
