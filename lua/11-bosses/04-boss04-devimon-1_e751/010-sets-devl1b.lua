-- wf2_f_devl1b.lua
-- Called by a sequence of an f_devl1b model: stores its position and copy number, so that Devimon can later reappear
-- at that place and that copy can be removed.
if not g_devl1b then
    g_devl1b = ""
end
if be:MDLisCallName("pos") == 1 then
    g_devl1b = be:MDLgetPosStr(0, 0, 0)
    g_Ramno = be:MDLgetRamNo()
end
