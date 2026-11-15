// Faery Tale Adventure - the Settings window (macOS): see settings.h
//
// The Keys tab lists what the game reads from the keyboard and mouse: the menu letters in
// letter_list (fmain.c), the moves and cheats in the main loop (fmain.c), and what sdl_pump
// handles itself (sdlsubs.c). The list is KEYS.md's: its tables, each under its heading, made into
// keys_table.h by utility/keys_table.awk when the game is built (the makefile), so the window and
// the document can't disagree. Change a key in KEYS.md.

#import <Cocoa/Cocoa.h>

#include "settings.h"

// MARK: the keys

typedef struct
{
    const char * keys;        // NULL: a section heading, its title in what
    const char * what;
} key_row;

static const key_row key_rows[] = {
#include "keys_table.h"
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

// a Keys table cell: wraps onto more lines rather than cut a long key or description short
static NSTextField * wrapping(NSString * text, NSFont * font, NSColor * colour)
{
    NSTextField * field = [NSTextField wrappingLabelWithString:text];
    field.font          = font;
    field.textColor     = colour;
    field.selectable    = NO;
    field.translatesAutoresizingMaskIntoConstraints = NO;
    [field setContentCompressionResistancePriority:NSLayoutPriorityDefaultLow
                                    forOrientation:NSLayoutConstraintOrientationHorizontal];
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

// a row's cell in a column: a heading is one cell across both (column nil)
static NSTextField * key_field(const key_row * r, NSTableColumn * column)
{
    CGFloat size = NSFont.systemFontSize;
    if (r->keys == NULL)
        return wrapping([NSString stringWithUTF8String:r->what],
                        [NSFont boldSystemFontOfSize:size],
                        NSColor.labelColor);
    if ([column.identifier isEqualToString:@"keys"])
        return wrapping([NSString stringWithUTF8String:r->keys],
                        [NSFont systemFontOfSize:size weight:NSFontWeightMedium],
                        NSColor.labelColor);
    return wrapping([NSString stringWithUTF8String:r->what],
                    [NSFont systemFontOfSize:size],
                    NSColor.secondaryLabelColor);
}

// room above a heading, to set it off from the section before, and above and below a row
#define HEADING_ABOVE 12
#define ROW_ABOVE     1
#define ROW_BELOW     3

// the width a cell's text wraps to: the column's, less the spacing between cells (a cell is
// that much narrower than its column) and the field's 2-point inset
static CGFloat text_width(NSTableView * table, NSTableColumn * column)
{
    return column.width - table.intercellSpacing.width - 2;
}

// a row tall enough for its cells' text, wrapped to their columns
- (CGFloat)tableView:(NSTableView *)table heightOfRow:(NSInteger)row
{
    const key_row * r = &key_rows[row];
    if (r->keys == NULL)
    {
        CGFloat w = table.bounds.size.width > 0 ? table.bounds.size.width - 2 : 480;
        NSSize  s = [key_field(r, nil).cell cellSizeForBounds:NSMakeRect(0, 0, w, CGFLOAT_MAX)];
        return ceil(s.height) + HEADING_ABOVE + ROW_BELOW;
    }
    CGFloat tallest = 0;
    for (NSTableColumn * column in table.tableColumns)
    {
        NSRect bounds = NSMakeRect(0, 0, text_width(table, column), CGFLOAT_MAX);
        NSSize s      = [key_field(r, column).cell cellSizeForBounds:bounds];
        tallest       = MAX(tallest, s.height);
    }
    return ceil(tallest) + ROW_ABOVE + ROW_BELOW;
}

// a column changed width (the window was resized, or the table first fitted to it): the rows
// are made again, so each cell wraps to its new width and each row's height follows
- (void)tableViewColumnDidResize:(NSNotification *)note
{
    [(NSTableView *)note.object reloadData];
}

- (NSView *)tableView:(NSTableView *)table viewForTableColumn:(NSTableColumn *)column row:(NSInteger)row
{
    const key_row * r     = &key_rows[row];
    NSTextField *   field = key_field(r, column);
    field.preferredMaxLayoutWidth =
        r->keys == NULL ? table.bounds.size.width - 2 : text_width(table, column);

    NSTableCellView * cell = [[NSTableCellView alloc] init];
    [cell addSubview:field];
    cell.textField = field;
    [NSLayoutConstraint activateConstraints:@[
        [field.leadingAnchor constraintEqualToAnchor:cell.leadingAnchor constant:2],
        [field.trailingAnchor constraintLessThanOrEqualToAnchor:cell.trailingAnchor],
        [field.topAnchor constraintEqualToAnchor:cell.topAnchor
                                        constant:r->keys == NULL ? HEADING_ABOVE : ROW_ABOVE],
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
