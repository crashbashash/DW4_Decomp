-- gbox15.lua
-- Runs when box group 15 is finished and sets flag 171 (box group 15 opened). start.lua puts this box into the stage
-- only while the flag is off, so it does not stand there again on a later visit. Where it stands and what is in it is
-- not known from the scripts.
be:FLGset(171, 1)
