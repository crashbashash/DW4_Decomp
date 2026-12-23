-- gbox04.lua
-- Runs when box group 4 is finished and sets flag 115. While that flag is off, start.lua puts the group into the
-- stage, so this box, once opened, does not stand there again when the party comes back.
be:FLGset(115, 1)
