-- gene11.lua
-- Runs when enemy group 11 is finished, the group that g_dwbutton1 switch 4 starts, and sets flag 138 (group 11
-- beaten). On later visits switch 4 is then already on. If the group was not beaten, the start of the stage clears
-- flag 168, which belongs to that switch.
be:FLGset(138, 1)
