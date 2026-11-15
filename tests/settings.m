// tests/settings.m: the Mac's Settings window (settings.m), built offscreen and never shown.
//
// The Keys tab is made from KEYS.md's tables (utility/keys_table.awk), so this counts KEYS.md's
// table rows itself and checks the window holds a heading for each table and a row for each of
// its key rows, in two columns, with no cell empty and no Markdown (** or `...` marks, \)
// left in; that a heading is never last or followed by another heading; and a few rows by name,
// the backquote among them, which KEYS.md has to escape; and that every cell wraps, rather than
// cut a long row short. Then Cmd+W closes the window and other
// keys go on to the window as before; and settings_init puts "Settings…" with Cmd+comma in the
// application menu, after About. Run with `make test`.

#import <Cocoa/Cocoa.h>

#include "settings.h"
#include "t.h"

#include <string.h>

// KEYS.md's key rows and tables, counted from the file itself
static void count_keys_md(int * rows, int * tables)
{
    *rows   = 0;
    *tables = 0;
    FILE * f = fopen("KEYS.md", "r");
    EXPECT(f != NULL);
    if (!f)
        return;
    char line[512];
    int  bars = 0;
    while (fgets(line, sizeof line, f))
    {
        if (line[0] != '|')
            continue;
        bars++;
        if (strncmp(line, "| ---", 5) == 0 || strncmp(line, "|---", 4) == 0)
            (*tables)++;
    }
    fclose(f);
    *rows = bars - 2 * *tables;        // less each table's header and its --- line
}

static NSView * find_view(NSView * in, Class cls)
{
    if ([in isKindOfClass:cls])
        return in;
    for (NSView * v in in.subviews)
    {
        NSView * found = find_view(v, cls);
        if (found)
            return found;
    }
    return nil;
}

static NSString * cell_text(NSTableView * table, NSInteger column, NSInteger row)
{
    NSTableCellView * cell = [table viewAtColumn:column row:row makeIfNecessary:YES];
    return cell.textField.stringValue;
}

static NSEvent * key_event(NSString * chars, NSEventModifierFlags mods, NSWindow * window)
{
    return [NSEvent keyEventWithType:NSEventTypeKeyDown
                            location:NSZeroPoint
                       modifierFlags:mods
                           timestamp:0
                        windowNumber:window.windowNumber
                             context:nil
                          characters:chars
         charactersIgnoringModifiers:chars
                           isARepeat:NO
                             keyCode:0];
}

int main(void)
{
    @autoreleasepool
    {
        [NSApplication sharedApplication];        // never run, and no window is ever shown
        NSApp.activationPolicy = NSApplicationActivationPolicyProhibited;

        // the window as settings_init and settings_show make it
        id         settings = [[NSClassFromString(@"FTASettings") alloc] init];
        NSWindow * window   = [settings valueForKey:@"window"];
        EXPECT(window != nil);
        EXPECT([window.title isEqualToString:@"Settings"]);
        EXPECT(!window.visible);

        NSTabView * tabs = (NSTabView *)find_view(window.contentView, [NSTabView class]);
        EXPECT(tabs != nil);
        EXPECT_EQ(tabs.numberOfTabViewItems, 2);
        NSInteger keys_at = [tabs indexOfTabViewItemWithIdentifier:@"keys"];
        EXPECT(keys_at != NSNotFound);
        if (!tabs || keys_at == NSNotFound)
            return t_done("settings", "no Keys tab");
        NSTabViewItem * keys_tab = [tabs tabViewItemAtIndex:keys_at];
        EXPECT([keys_tab.label isEqualToString:@"Keys"]);
        [tabs selectTabViewItem:keys_tab];
        [window setFrame:NSMakeRect(0, 0, 540, 640) display:NO];
        [window layoutIfNeeded];

        NSTableView * table = (NSTableView *)find_view(keys_tab.view, [NSTableView class]);
        EXPECT(table != nil);
        if (!table)
            return t_done("settings", "no Keys table");
        EXPECT_EQ(table.numberOfColumns, 2);

        // a heading for each of KEYS.md's tables, a row for each of its key rows
        int md_rows, md_tables;
        count_keys_md(&md_rows, &md_tables);
        EXPECT(md_rows > 60);
        EXPECT(md_tables > 8);

        NSInteger n = table.numberOfRows;
        int       headings = 0, keys = 0, bad = 0;
        BOOL      saw_backquote = NO, saw_settings = NO, saw_option = NO, saw_playstation = NO;
        id<NSTableViewDelegate> delegate = table.delegate;
        for (NSInteger row = 0; row < n; row++)
        {
            BOOL heading = [delegate tableView:table isGroupRow:row];
            EXPECT(![delegate tableView:table shouldSelectRow:row]);
            NSString * a = cell_text(table, 0, row);
            NSString * b = heading ? nil : cell_text(table, 1, row);
            if (heading)
            {
                headings++;
                if (row == n - 1 || [delegate tableView:table isGroupRow:row + 1])
                {
                    T_FAIL("heading \"%s\" has no rows under it", a.UTF8String);
                    bad++;
                }
                if (row == 0 && ![a isEqualToString:@"Moving and fighting"])
                    T_FAIL("the first heading is \"%s\"", a.UTF8String);
            }
            else
            {
                keys++;
                if (row == 0)
                    T_FAIL("the table starts with a key row, not a heading");
            }
            for (NSString * s in heading ? @[ a ? a : @"" ] : @[ a ? a : @"", b ? b : @"" ])
            {
                if (s.length == 0 || [s containsString:@"**"] || [s containsString:@"\\"] ||
                    ([s hasPrefix:@"`"] && s.length > 1 && [s hasSuffix:@"`"]))
                {
                    if (bad++ < 5)
                        T_FAIL("row %ld has the cell \"%s\"", (long)row, s.UTF8String);
                }
            }
            if (!heading && [a isEqualToString:@"` (backquote)"])
                saw_backquote = [b hasPrefix:@"Save a screenshot"];
            if (!heading && [a hasPrefix:@"⌘,"])
                saw_settings = YES;
            if (!heading && [a isEqualToString:@"Option (Alt), held"])
                saw_option = YES;
            if (!heading && [a isEqualToString:@"PlayStation pad"])
                saw_playstation = YES;
        }
        EXPECT_EQ(bad, 0);
        EXPECT_EQ(headings, md_tables);
        EXPECT_EQ(keys, md_rows);
        EXPECT(saw_backquote);
        EXPECT(saw_settings);
        EXPECT(saw_option);
        EXPECT(saw_playstation);

        // every cell wraps onto more lines rather than cut a long key or description short
        int cut = 0;
        for (NSInteger row = 0; row < n; row++)
        {
            BOOL heading = [delegate tableView:table isGroupRow:row];
            for (NSInteger col = 0; col < (heading ? 1 : 2); col++)
            {
                NSTableCellView * cell = [table viewAtColumn:col row:row makeIfNecessary:YES];
                NSTextField *     f    = cell.textField;
                if (!f.cell.wraps || f.maximumNumberOfLines != 0 ||
                    f.lineBreakMode != NSLineBreakByWordWrapping)
                    cut++;
            }
        }
        EXPECT_EQ(cut, 0);

        // and a row with a long description is made taller for it: the K row (a key for a door)
        // against the I row
        NSInteger k_row = -1, i_row = -1;
        for (NSInteger row = 0; row < n; row++)
        {
            if ([delegate tableView:table isGroupRow:row])
                continue;
            NSString * key = cell_text(table, 0, row);
            if ([key isEqualToString:@"K"])
                k_row = row;
            if ([key isEqualToString:@"I"])
                i_row = row;
        }
        EXPECT(k_row >= 0 && i_row >= 0);
        if (k_row >= 0 && i_row >= 0)
        {
            CGFloat k = [delegate tableView:table heightOfRow:k_row];
            CGFloat i = [delegate tableView:table heightOfRow:i_row];
            EXPECT(i > 10);
            EXPECT(k > i * 1.5);
        }

        // Cmd+W closes it; anything else goes on to the window as before
        EXPECT([window performKeyEquivalent:key_event(@"w", NSEventModifierFlagCommand, window)]);
        EXPECT(![window performKeyEquivalent:key_event(@"q", NSEventModifierFlagCommand, window)]);
        EXPECT(![window performKeyEquivalent:key_event(@"w", NSEventModifierFlagCommand |
                                                                   NSEventModifierFlagShift,
                                                       window)]);
        EXPECT(!window.visible);

        // settings_init: "Settings…" with Cmd+comma, after About and a separator
        NSMenu *     bar      = [[NSMenu alloc] initWithTitle:@""];
        NSMenuItem * app_item = [[NSMenuItem alloc] initWithTitle:@"" action:nil keyEquivalent:@""];
        NSMenu *     app      = [[NSMenu alloc] initWithTitle:@"fta"];
        [app addItemWithTitle:@"About fta" action:nil keyEquivalent:@""];
        [app addItemWithTitle:@"Quit fta" action:nil keyEquivalent:@"q"];
        app_item.submenu = app;
        [bar addItem:app_item];
        NSApp.mainMenu = bar;
        settings_init();
        EXPECT_EQ(app.numberOfItems, 4);
        EXPECT([app itemAtIndex:1].separatorItem);
        NSMenuItem * item = [app itemAtIndex:2];
        EXPECT([item.title isEqualToString:@"Settings…"]);
        EXPECT([item.keyEquivalent isEqualToString:@","]);
        EXPECT(item.action == @selector(show:));
        EXPECT(item.target != nil);
    }
    return t_done("settings", "the Keys tab is KEYS.md's tables; Cmd+W; the menu item");
}
