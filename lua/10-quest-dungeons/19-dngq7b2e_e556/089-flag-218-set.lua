-- gbox31.lua
-- Runs when box group 31 is finished and only sets flag 218 (this group is done). No script of this stage asks for
-- the flag. Unlike most box groups here, it leaves the quest's points (counter 3) as they are; why is not known.
be:FLGset(218, 1)
