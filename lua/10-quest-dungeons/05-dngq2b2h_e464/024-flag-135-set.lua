-- gbox02.lua
-- Runs when box group GBOX-02 is finished: sets flag 135. The stage's start script starts the box group GBOX-V02 only
-- while this flag is off.
be:FLGset(135, 1)
