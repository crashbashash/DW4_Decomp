-- callshop.lua
-- Runs when a player accepts the Call Keeper's offer to call friends (first choice in bML01007.lua). It closes the
-- talk and takes the party to stage stagIS13. With four players the party is already full: she says so, explains how
-- to split up, and the talk ends.

-- Four is the most a party can have, so nobody else can be called.
if be:SYSgetPlayerNinzu() == 4 then
    mswkSpecial001 = "TALKFONT02/font00/I<34>"
    funcOneMessage(mswkSpecial001)
    mswkSpecial002 = "TALKFONT02/font00/I<35>"
    funcOneMessage(mswkSpecial002)
    funcCloseMessage("talk", "n_digilff", "デジルフ")
    be:DMrun()
else
    -- Close the talk window, her picture and the name, and wait until the window is gone.
    be:DMsetSD("MODELCTRL", "i_talkwn", 0, "SQ_CLOSEL")
    be:DMsetSD("MODELCTRL", "n_digilffic", 0, "SQ_CLOSEL")
    be:DMsetSD("TEXTCTL", nil, -1, "SWITCH", "TALKFONT03/font00/CLR")
    be:DMchkSD("MODELCTRL", "i_talkwn", 0, "ISRUN", "!=0")
    -- g_npcRamNo: which copy of the Digi-Elf is being talked to.
    be:DMsetSD("MODELCTRL", "n_digilff", g_npcRamNo, "SQ_WAIT")
    be:sd("PLAYER", nil, -1, "OFCTRL")
    -- The picture is covered, and 90 frames later the stage changes.
    be:DMsetSD("MODELCTRL", "i_fadewn01", 0, "GENERATE", "SQ_STCHANGE01", 0)
    be:DMsetSD("STAGECTL", nil, -1, "NEXTSTAGE", "stagIS13", 90)
    be:DMrun()
end
