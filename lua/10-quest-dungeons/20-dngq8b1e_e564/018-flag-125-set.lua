-- gbox03.lua
-- When box group 3 of this stage is finished, sets flag 125, so that the stage's setup (start.lua) does not put this
-- box out again when the party comes back.
be:FLGset(125, 1)
