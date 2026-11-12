// Faery Tale Adventure - the Settings window (macOS): see settings.h
//
// The Keys tab lists what the game reads from the keyboard and mouse: the menu letters in
// letter_list (fmain.c), the moves and cheats in the main loop (fmain.c), and what sdl_pump
// handles itself (sdlsubs.c). KEYS.md has the same list; change both together.

#import <Cocoa/Cocoa.h>

#include "settings.h"

// MARK: the keys

typedef struct
{
    const char * keys;        // NULL: a section heading, its title in what
    const char * what;
} key_row;

static const key_row key_rows[] = {
    {NULL, "Moving and fighting"},
    {"Keypad 8 / 2 / 4 / 6", "Walk north, south, west or east"},
    {"Keypad 7 / 9 / 1 / 3", "Walk diagonally"},
    {"Click on the compass", "Walk that way"},
    {"0 or keypad 0, held", "Fight: hold it and walk into an enemy"},
    {"Right mouse button, held", "Fight"},

    {NULL, "Items"},
    {"I", "List what you are carrying"},
    {"T", "Take the object you are next to"},
    {"U", "Open the Use menu"},
    {"G", "Give something to the person you are next to"},
    {"Click Look", "Look around (it has no key)"},

    {NULL, "Talk (stand next to someone)"},
    {"S", "Say: talk to them"},
    {"A", "Ask them about things"},
    {"Y", "Yell: reaches people further away"},

    {NULL, "Use"},
    {"1 to 7", "Dirk, mace, sword, bow, wand, lasso, shell"},
    {"K, then 1 to 6", "Use a key: gold, green, blue, red, grey or white"},

    {NULL, "Buy (next to a shopkeeper)"},
    {"O", "Food"},
    {"R", "Arrows"},
    {"8", "Vial"},
    {"C", "Mace"},
    {"W", "Sword"},
    {"B", "Bow"},
    {"E", "Totem"},

    {NULL, "Magic"},
    {"F1 to F7", "Stone, jewel, vial, orb, totem, ring, skull"},

    {NULL, "Game"},
    {"Space", "Pause"},
    {"M", "Music on or off"},
    {"F", "Sound effects on or off"},
    {"Q", "Quit"},
    {"L", "Load a saved game"},
    {"Save menu, then V", "Save the game"},
    {"Save menu, then X", "Leave the Save menu"},

    {NULL, "Added by this port"},
    {"⌘,", "Settings (this window)"},
    {"F10", "Painted art on or off"},
    {"F12", "Smoothing filter on or off"},
    {"` (backquote)", "Save a screenshot in logs/"},
    {"Ctrl+C or Ctrl+Esc", "Quit at once"},

    {NULL, "Game pad (buttons named as on an Xbox pad)"},
    {"PlayStation pad", "A is Cross, B Circle, X Square, Y Triangle"},
    {"Left stick", "Walk; let go to stop"},
    {"A or R2, held", "Fight"},
    {"B / X / Y", "Look / Take / Say"},
    {"L3 / R3 (press a stick)", "Ask / Yell"},
    {"L1 / R1", "Previous / next weapon you carry"},
    {"Menu", "Pause; skips the opening"},
    {"View", "List what you are carrying"},

    {NULL, "Debug cheats left in the 1987 code"},
    {"Ctrl+arrow keys", "Jump a long way in that direction"},
    {"Ctrl+F9", "Move time on (day to night)"},
    {"Ctrl+F10", "Show the map coordinates"},
    {"Ctrl+=", "Show the coordinates"},
    {"Ctrl+B", "Bring the swan, and the lasso to ride it"},
    {"Ctrl+. (full stop)", "Add a few random items"},
    {"Ctrl+R", "Play the princess's rescue"},
    {"Option, held", "Time passes quickly"},
};

#define KEY_ROW_COUNT (sizeof(key_rows) / sizeof(key_rows[0]))

// MARK: the window

@interface FTASettings : NSObject <NSTableViewDataSource, NSTableViewDelegate>
@property (strong) NSWindow * window;
- (void)show:(id)sender;
@end

// Cmd+W closes it: the menu bar SDL builds has no Close item to do that
@interface FTASettingsWindow : NSWindow
@end

@implementation FTASettingsWindow
- (BOOL)performKeyEquivalent:(NSEvent *)event
{
    NSEventModifierFlags mods = event.modifierFlags & NSEventModifierFlagDeviceIndependentFlagsMask;
    if (mods == NSEventModifierFlagCommand && [event.charactersIgnoringModifiers isEqualToString:@"w"])
    {
        [self performClose:nil];
        return YES;
    }
    return [super performKeyEquivalent:event];
}
@end

static NSTextField * label(NSString * text, NSFont * font, NSColor * colour)
{
    NSTextField * field = [NSTextField labelWithString:text];
    field.font          = font;
    field.textColor     = colour;
    field.lineBreakMode = NSLineBreakByTruncatingTail;
    field.translatesAutoresizingMaskIntoConstraints = NO;
    return field;
}

@implementation FTASettings

- (NSView *)gameTab
{
    NSView *      view = [[NSView alloc] init];
    NSTextField * text = label(@"Game settings will go here.",
                               [NSFont systemFontOfSize:NSFont.systemFontSize],
                               NSColor.secondaryLabelColor);
    [view addSubview:text];
    [NSLayoutConstraint activateConstraints:@[
        [text.centerXAnchor constraintEqualToAnchor:view.centerXAnchor],
        [text.centerYAnchor constraintEqualToAnchor:view.centerYAnchor],
    ]];
    return view;
}

- (NSView *)keysTab
{
    NSTableView * table = [[NSTableView alloc] init];
    table.headerView    = nil;
    table.style         = NSTableViewStylePlain;
    table.selectionHighlightStyle = NSTableViewSelectionHighlightStyleNone;
    table.usesAlternatingRowBackgroundColors = NO;
    table.intercellSpacing = NSMakeSize(12, 4);
    table.dataSource       = self;
    table.delegate         = self;

    NSTableColumn * keys = [[NSTableColumn alloc] initWithIdentifier:@"keys"];
    keys.width           = 190;
    [table addTableColumn:keys];
    NSTableColumn * what = [[NSTableColumn alloc] initWithIdentifier:@"what"];
    what.width           = 300;
    [table addTableColumn:what];
    table.columnAutoresizingStyle = NSTableViewLastColumnOnlyAutoresizingStyle;

    NSScrollView * scroll        = [[NSScrollView alloc] init];
    scroll.documentView          = table;
    scroll.hasVerticalScroller   = YES;
    scroll.autohidesScrollers    = YES;
    scroll.drawsBackground       = NO;
    table.backgroundColor        = NSColor.clearColor;
    return scroll;
}

- (instancetype)init
{
    self = [super init];
    if (!self)
        return nil;

    NSTabView * tabs = [[NSTabView alloc] init];

    NSTabViewItem * game = [[NSTabViewItem alloc] initWithIdentifier:@"game"];
    game.label           = @"Game";
    game.view            = [self gameTab];
    [tabs addTabViewItem:game];

    NSTabViewItem * keys = [[NSTabViewItem alloc] initWithIdentifier:@"keys"];
    keys.label           = @"Keys";
    keys.view            = [self keysTab];
    [tabs addTabViewItem:keys];

    self.window = [[FTASettingsWindow alloc]
        initWithContentRect:NSMakeRect(0, 0, 540, 480)
                  styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable |
                            NSWindowStyleMaskResizable
                    backing:NSBackingStoreBuffered
                      defer:YES];
    self.window.title              = @"Settings";
    self.window.releasedWhenClosed = NO;
    self.window.contentMinSize     = NSMakeSize(420, 300);

    NSView * content = self.window.contentView;
    tabs.translatesAutoresizingMaskIntoConstraints = NO;
    [content addSubview:tabs];
    [NSLayoutConstraint activateConstraints:@[
        [tabs.topAnchor constraintEqualToAnchor:content.topAnchor constant:12],
        [tabs.bottomAnchor constraintEqualToAnchor:content.bottomAnchor constant:-16],
        [tabs.leadingAnchor constraintEqualToAnchor:content.leadingAnchor constant:16],
        [tabs.trailingAnchor constraintEqualToAnchor:content.trailingAnchor constant:-16],
    ]];
    [self.window center];
    return self;
}

- (void)show:(id)sender
{
    (void)sender;
    // the first time, centred over the game's window, on whichever display that is on
    NSWindow * game = NSApp.keyWindow ? NSApp.keyWindow : NSApp.mainWindow;
    if (!self.window.visible && game && game != self.window)
    {
        NSRect g = game.frame;
        NSRect f = self.window.frame;
        [self.window setFrameOrigin:NSMakePoint(NSMidX(g) - f.size.width / 2,
                                                NSMidY(g) - f.size.height / 2)];
    }
    [self.window makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];
}

// MARK: the Keys table

- (NSInteger)numberOfRowsInTableView:(NSTableView *)table
{
    (void)table;
    return KEY_ROW_COUNT;
}

- (BOOL)tableView:(NSTableView *)table isGroupRow:(NSInteger)row
{
    (void)table;
    return key_rows[row].keys == NULL;
}

- (BOOL)tableView:(NSTableView *)table shouldSelectRow:(NSInteger)row
{
    (void)table;
    (void)row;
    return NO;
}

- (CGFloat)tableView:(NSTableView *)table heightOfRow:(NSInteger)row
{
    (void)table;
    return key_rows[row].keys == NULL ? 30 : 20;
}

- (NSView *)tableView:(NSTableView *)table viewForTableColumn:(NSTableColumn *)column row:(NSInteger)row
{
    (void)table;
    const key_row * r = &key_rows[row];
    CGFloat         size = NSFont.systemFontSize;

    NSTextField * field;
    if (r->keys == NULL)        // a heading: one cell across both columns
        field = label([NSString stringWithUTF8String:r->what],
                      [NSFont boldSystemFontOfSize:size],
                      NSColor.labelColor);
    else if ([column.identifier isEqualToString:@"keys"])
        field = label([NSString stringWithUTF8String:r->keys],
                      [NSFont systemFontOfSize:size weight:NSFontWeightMedium],
                      NSColor.labelColor);
    else
        field = label([NSString stringWithUTF8String:r->what],
                      [NSFont systemFontOfSize:size],
                      NSColor.secondaryLabelColor);

    NSTableCellView * cell = [[NSTableCellView alloc] init];
    [cell addSubview:field];
    cell.textField = field;
    [NSLayoutConstraint activateConstraints:@[
        [field.leadingAnchor constraintEqualToAnchor:cell.leadingAnchor constant:2],
        [field.trailingAnchor constraintLessThanOrEqualToAnchor:cell.trailingAnchor],
        [field.bottomAnchor constraintEqualToAnchor:cell.bottomAnchor constant:-3],
    ]];
    return cell;
}

@end

// MARK: the C side

static FTASettings * settings;

void settings_show(void)
{
    if (NSApp == nil)        // no Cocoa: the headless video driver
        return;
    if (settings == nil)
        settings = [[FTASettings alloc] init];
    [settings show:nil];
}

void settings_init(void)
{
    if (NSApp == nil)
        return;
    if (settings == nil)
        settings = [[FTASettings alloc] init];

    // after About in the application menu, as in every Mac app
    NSMenu * app = [NSApp.mainMenu itemAtIndex:0].submenu;
    if (app == nil)
        return;
    NSMenuItem * item = [[NSMenuItem alloc] initWithTitle:@"Settings…"
                                                   action:@selector(show:)
                                            keyEquivalent:@","];
    item.target       = settings;
    NSInteger at      = app.numberOfItems > 0 ? 1 : 0;
    [app insertItem:[NSMenuItem separatorItem] atIndex:at];
    [app insertItem:item atIndex:at + 1];
}
