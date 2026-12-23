-- gbox03.lua
-- Runs when box group 3 is finished and sets flag 114. While that flag is off, start.lua puts the group into the
-- stage, so this box, once opened, does not stand there again when the party comes back.
be:FLGset(114, 1)
