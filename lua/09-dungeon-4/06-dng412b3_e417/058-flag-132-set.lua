-- gbox07.lua
-- Runs when box group 7 is finished: sets flag 132, which keeps this box from standing there again. The stage's start
-- script puts the group up only while the flag is off; nothing else in this stage depends on it.
be:FLGset(132, 1)
