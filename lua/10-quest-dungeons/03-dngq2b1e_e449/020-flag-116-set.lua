-- gbox05.lua
-- Runs when box group 5 (GBOX-E05) of this stage is finished and sets flag 116. start.lua puts this group into the
-- stage only while the flag is off, so this box, once opened, does not stand there again when the party comes back
-- during the same quest.
be:FLGset(116, 1)
