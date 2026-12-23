-- n_dorumon_00h.lua
-- Trade talk of the first Dorumon (copy 0) on the middle difficulty (h = hard), started by hit_n_dorumon.lua when a
-- player addresses him. He looks for key item 11, the Offering, then for one armor and seven weapons of player 1, and
-- offers a fixed weapon or armor for the first one found. If the player accepts, itemchange40.lua carries out the
-- trade; with nothing to trade he only talks.

-- g_SItem... is the item he wants and takes, g_TItem... the one he gives (table and row). The exchange script reads
-- them. 0 means no trade was found.
g_SItemDB = 0
funcOpenMessage("talk", "n_dorumon", "ドルモン")
if be:SYSctlFlagFolder("IS", 11) == 1 then
    -- Wants the Offering (key item 11, kept for the whole party), gives Rune Blade alpha.
    mswk61316 = "TALKFONT02/font00/I<178>"
    funcOneMessage(mswk61316)
    mswk61317 = "TALKFONT02/font00/I<179>"
    funcOneMessage(mswk61317)
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 60
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 15, 0, 0) == 1 then
    -- Wants Bolt Board alpha (armor2 holds the Boards), gives Soul Burn alpha.
    mswk61318 = "TALKFONT02/font00/I<180>"
    funcOneMessage(mswk61318)
    mswk61319 = "TALKFONT02/font00/I<181>"
    funcOneMessage(mswk61319)
    g_SItemDB = "armor2"
    g_SItemID = 15
    g_TItemDB = "weapon"
    g_TItemID = 20
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 10, 0, 0) == 1 then
    -- Wants Crusher alpha, gives Beam Magnum gamma.
    mswk61320 = "TALKFONT02/font00/I<182>"
    funcOneMessage(mswk61320)
    mswk61321 = "TALKFONT02/font00/I<183>"
    funcOneMessage(mswk61321)
    g_SItemDB = "weapon"
    g_SItemID = 10
    g_TItemDB = "weapon"
    g_TItemID = 202
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 35, 0, 0) == 1 then
    -- Wants Victor Sword alpha, gives Beam Magnum alpha.
    mswk61322 = "TALKFONT02/font00/I<184>"
    funcOneMessage(mswk61322)
    mswk61323 = "TALKFONT02/font00/I<185>"
    funcOneMessage(mswk61323)
    g_SItemDB = "weapon"
    g_SItemID = 35
    g_TItemDB = "weapon"
    g_TItemID = 200
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 85, 0, 0) == 1 then
    -- Wants Denji Prince alpha, gives Bone Blade beta.
    mswk61324 = "TALKFONT02/font00/I<186>"
    funcOneMessage(mswk61324)
    mswk61325 = "TALKFONT02/font00/I<187>"
    funcOneMessage(mswk61325)
    g_SItemDB = "weapon"
    g_SItemID = 85
    g_TItemDB = "weapon"
    g_TItemID = 126
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 201, 0, 0) == 1 then
    -- Wants Beam Magnum beta, gives Fang Smasher beta (called Blood Horn in the talk).
    mswk61326 = "TALKFONT02/font00/I<188>"
    funcOneMessage(mswk61326)
    mswk61327 = "TALKFONT02/font00/I<189>"
    funcOneMessage(mswk61327)
    g_SItemDB = "weapon"
    g_SItemID = 201
    g_TItemDB = "weapon"
    g_TItemID = 116
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 76, 0, 0) == 1 then
    -- Wants Kamikiri Maru beta, gives Mana Board alpha.
    mswk61328 = "TALKFONT02/font00/I<190>"
    funcOneMessage(mswk61328)
    mswk61329 = "TALKFONT02/font00/I<191>"
    funcOneMessage(mswk61329)
    g_SItemDB = "weapon"
    g_SItemID = 76
    g_TItemDB = "armor2"
    g_TItemID = 36
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 51, 0, 0) == 1 then
    -- Wants Dyno Tooth beta, gives Battle Hawk delta.
    mswk61330 = "TALKFONT02/font00/I<192>"
    funcOneMessage(mswk61330)
    mswk61331 = "TALKFONT02/font00/I<193>"
    funcOneMessage(mswk61331)
    g_SItemDB = "weapon"
    g_SItemID = 51
    g_TItemDB = "weapon"
    g_TItemID = 3
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 78, 0, 0) == 1 then
    -- Wants Kamikiri Maru delta, gives Ankokuten alpha.
    mswk61332 = "TALKFONT02/font00/I<194>"
    funcOneMessage(mswk61332)
    mswk61333 = "TALKFONT02/font00/I<195>"
    funcOneMessage(mswk61333)
    g_SItemDB = "weapon"
    g_SItemID = 78
    g_TItemDB = "weapon"
    g_TItemID = 95
else
    -- None of the items is there: two pages, and the talk ends.
    mswk61334 = "TALKFONT02/font00/I<196>"
    funcOneMessage(mswk61334)
    mswk61335 = "TALKFONT02/font00/I<197>"
    funcOneMessage(mswk61335)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
end
-- A trade was found: the player accepts (first line) or declines (second line).
if g_SItemDB ~= 0 then
    mswk61336 = "TALKFONT02/font01/I<71>"
    mswk61337 = "TALKFONT02/font02/I<72>"
    mswk61338 = "TALKFONT02/font00/I<198>"
    mswk61339 = "TALKFONT02/font00/I<199>"
    funcChoiceMessage(mswk61336, mswk61337)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    be:DMcase(0)
    funcOneMessage(mswk61338)
    -- The exchange script for Dorumon: takes the one item, gives the other and sets flag 388 (the middle of the quest
    -- Trader Hall).
    be:DMsetLua("itemchange40.lua")
    be:DMcase(1)
    funcOneMessage(mswk61339)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
    be:DMswtEnd()
end
be:DMrun()
