-- gbox08.lua
-- Runs when box group 8 of this stage is finished. Sets flag 152 (box group 8 finished); start.lua puts this box up
-- only while it is off, so it does not come again when the stage is next entered.
be:FLGset(152, 1)
