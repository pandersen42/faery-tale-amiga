# The Settings window's Keys tab, from KEYS.md: awk -f utility/keys_table.awk KEYS.md > keys_table.h
#
# Each table in KEYS.md becomes a heading row (the nearest ## or ### heading above it) and then
# its rows, as key_row initialisers for settings.m. A table's header row (the one above its
# "| --- |" line) and the text between the tables are left out. Markdown in a cell is taken off:
# ** and ` marks, and \` and \| become ` and |. A row without exactly two cells stops the build.
# The makefile runs this whenever KEYS.md changes.

function cell(text)
{
    gsub(/^[ \t]+|[ \t]+$/, "", text)
    gsub(/\\\|/, "\001", text)            # \| inside a cell, kept apart from the separators
    gsub(/\\`/, "\002", text)             # \` : a backquote meant literally
    gsub(/\*\*/, "", text)
    gsub(/`/, "", text)
    gsub(/\001/, "|", text)
    gsub(/\002/, "`", text)
    gsub(/\\/, "\\\\", text)              # then as a C string
    gsub(/"/, "\\\"", text)
    return text
}

function flush()
{
    if (row == "")
        return
    line = row
    gsub(/\\\|/, "\001", line)            # so split() doesn't cut at an escaped bar
    sub(/^\|/, "", line)
    sub(/\|[ \t]*$/, "", line)
    n = split(line, cells, "|")
    if (n != 2)
    {
        printf("KEYS.md:%d: a key row needs two cells, this has %d\n", rowline, n) > "/dev/stderr"
        failed = 1
        exit 1
    }
    gsub(/\001/, "\\|", cells[1])
    gsub(/\001/, "\\|", cells[2])
    if (heading != "")
    {
        printf("    {NULL, \"%s\"},\n", cell(heading))
        heading = ""
    }
    printf("    {\"%s\", \"%s\"},\n", cell(cells[1]), cell(cells[2]))
    rows++
    row = ""
}

BEGIN {
    print "// The Settings window's Keys tab, made from KEYS.md by utility/keys_table.awk when the"
    print "// game is built: edit KEYS.md, not this."
}

/^##+ / {
    flush()
    heading = $0
    sub(/^#+ +/, "", heading)
    next
}

/^\|[ \t]*-+/ {        # the line under a table's header: the row above it was the header
    row = ""
    next
}

/^\|/ {
    flush()
    row     = $0
    rowline = NR
    next
}

{ flush() }

END {
    if (failed)
        exit 1
    flush()
    if (rows == 0)
    {
        print "KEYS.md: no key rows found" > "/dev/stderr"
        exit 1
    }
}
