-- n_dorumon_00h.lua
-- Trade talk of the first Dorumon (copy 0) on hard difficulty, started when a player hits him. He looks for the
-- Strange Figurine (key item 11), then one armour and seven weapons, and offers a fixed weapon or armour for the
-- first one found. If the player accepts, itemchange40.lua swaps the items and sets flag 388 (the middle of the quest
-- Trader Hall); with nothing to trade he only talks.
g_SItemDB = 0
funcOpenMessage("talk", "n_dorumon", "ドルモン")
-- Key item 11 is the Strange Figurine, the offering among the party's key items. He gives Rune Blade alpha for it.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61316 = "TALKFONT02/font00/I<178>"
    funcOneMessage(mswk61316)
    mswk61317 = "TALKFONT02/font00/I<179>"
    funcOneMessage(mswk61317)
    -- g_SItem... is what the player gives, g_TItem... what he gets: table and row. The item change script reads them.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 60
-- Only player 1's folder is searched (the 0). armor2 holds the boards. Bolt Board alpha for Soul Burn alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 15, 0, 0) == 1 then
    mswk61318 = "TALKFONT02/font00/I<180>"
    funcOneMessage(mswk61318)
    mswk61319 = "TALKFONT02/font00/I<181>"
    funcOneMessage(mswk61319)
    g_SItemDB = "armor2"
    g_SItemID = 15
    g_TItemDB = "weapon"
    g_TItemID = 20
-- Crusher alpha for Beam Magnum gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 10, 0, 0) == 1 then
    mswk61320 = "TALKFONT02/font00/I<182>"
    funcOneMessage(mswk61320)
    mswk61321 = "TALKFONT02/font00/I<183>"
    funcOneMessage(mswk61321)
    g_SItemDB = "weapon"
    g_SItemID = 10
    g_TItemDB = "weapon"
    g_TItemID = 202
-- Victor Sword alpha for Beam Magnum alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 35, 0, 0) == 1 then
    mswk61322 = "TALKFONT02/font00/I<184>"
    funcOneMessage(mswk61322)
    mswk61323 = "TALKFONT02/font00/I<185>"
    funcOneMessage(mswk61323)
    g_SItemDB = "weapon"
    g_SItemID = 35
    g_TItemDB = "weapon"
    g_TItemID = 200
-- Denji Prince alpha for Bone Blade beta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 85, 0, 0) == 1 then
    mswk61324 = "TALKFONT02/font00/I<186>"
    funcOneMessage(mswk61324)
    mswk61325 = "TALKFONT02/font00/I<187>"
    funcOneMessage(mswk61325)
    g_SItemDB = "weapon"
    g_SItemID = 85
    g_TItemDB = "weapon"
    g_TItemID = 126
-- Beam Magnum beta for Fang Smasher beta (weapon 116; the talk calls it Blood Horn beta).
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 201, 0, 0) == 1 then
    mswk61326 = "TALKFONT02/font00/I<188>"
    funcOneMessage(mswk61326)
    mswk61327 = "TALKFONT02/font00/I<189>"
    funcOneMessage(mswk61327)
    g_SItemDB = "weapon"
    g_SItemID = 201
    g_TItemDB = "weapon"
    g_TItemID = 116
-- Kamikiri Maru beta for Mana Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 76, 0, 0) == 1 then
    mswk61328 = "TALKFONT02/font00/I<190>"
    funcOneMessage(mswk61328)
    mswk61329 = "TALKFONT02/font00/I<191>"
    funcOneMessage(mswk61329)
    g_SItemDB = "weapon"
    g_SItemID = 76
    g_TItemDB = "armor2"
    g_TItemID = 36
-- Dyno Tooth beta for Battle Hawk delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 51, 0, 0) == 1 then
    mswk61330 = "TALKFONT02/font00/I<192>"
    funcOneMessage(mswk61330)
    mswk61331 = "TALKFONT02/font00/I<193>"
    funcOneMessage(mswk61331)
    g_SItemDB = "weapon"
    g_SItemID = 51
    g_TItemDB = "weapon"
    g_TItemID = 3
-- Kamikiri Maru delta for Ankokuten alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 78, 0, 0) == 1 then
    mswk61332 = "TALKFONT02/font00/I<194>"
    funcOneMessage(mswk61332)
    mswk61333 = "TALKFONT02/font00/I<195>"
    funcOneMessage(mswk61333)
    g_SItemDB = "weapon"
    g_SItemID = 78
    g_TItemDB = "weapon"
    g_TItemID = 95
-- Nothing he wants: he says so and sends the player to look around, and the window closes.
else
    mswk61334 = "TALKFONT02/font00/I<196>"
    funcOneMessage(mswk61334)
    mswk61335 = "TALKFONT02/font00/I<197>"
    funcOneMessage(mswk61335)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
end
-- Something was found (g_SItemDB is no longer 0): the player chooses whether to trade.
if g_SItemDB ~= 0 then
    mswk61336 = "TALKFONT02/font01/I<71>"
    mswk61337 = "TALKFONT02/font02/I<72>"
    mswk61338 = "TALKFONT02/font00/I<198>"
    mswk61339 = "TALKFONT02/font00/I<199>"
    funcChoiceMessage(mswk61336, mswk61337)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: he thanks, and itemchange40.lua takes the one item and gives the other.
    be:DMcase(0)
    funcOneMessage(mswk61338)
    be:DMsetLua("itemchange40.lua")
    -- Refused: a farewell, and nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61339)
    funcCloseMessage("talk", "n_dorumon", "ドルモン")
    be:DMswtEnd()
end
be:DMrun()
