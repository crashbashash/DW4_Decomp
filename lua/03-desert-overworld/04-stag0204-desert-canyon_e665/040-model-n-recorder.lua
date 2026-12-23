-- startnpc.lua
-- Places the three recorders (n_recorder) in the desert canyon. A player who hits a recorder gets its message, a few
-- pages in a window. All three are placed each time the script runs, whatever the flags.

-- Always true, here and below: no recorder depends on a flag.
if 1 == 1 then
    -- Recorder 0; its message is n_recorder_00.lua. It begins with SQ_SETREO, the other two with SQ_SETDLF; what the
    -- two sequences look like is not known.
    be:sd("MODELCTRL", "n_recorder", 0, "GENERATE", "SQ_SETREO/V<395,109.540,-155>/V<0,0,0>")
end
if 1 == 1 then
    -- Recorder 1; its message is n_recorder_01.lua.
    be:sd("MODELCTRL", "n_recorder", 1, "GENERATE", "SQ_SETDLF/V<340,60,395>/V<0,0,0>")
end
if 1 == 1 then
    -- Recorder 2; its message is n_recorder_02.lua.
    be:sd("MODELCTRL", "n_recorder", 2, "GENERATE", "SQ_SETDLF/V<115,110,-155>/V<0,0,0>")
end
