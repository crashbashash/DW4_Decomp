-- ded_g_d2dktower.lua
-- Runs when a g_d2dktower object is destroyed: copy 0 sets flag 131, copy 1 flag 132. While 131 is off, finished
-- enemy groups 5 and 10 to 12 are restarted; while 132 is off, groups 8 and 13 to 15 are.
if be:MDLgetRamNo() == 0 then
    be:FLGset(131, 1)
elseif be:MDLgetRamNo() == 1 then
    be:FLGset(132, 1)
end
