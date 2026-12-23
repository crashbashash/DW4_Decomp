-- n_agumon_01h.lua
-- Trade talk of the second Agumon (copy 1) on hard difficulty, started by hit_n_agumon.lua when a player speaks to
-- him. He offers a fixed weapon or armor for the first thing on his list that the first player has: key item 11 (the
-- Offering, or Strange Figurine), seven weapons or one armor. If the player accepts, itemchange97.lua, this Agumon's
-- own trade script, swaps the items.
g_SItemDB = 0
funcOpenMessage("talk", "n_agumon", "アグモン")
-- Key item 11, the Offering (or Strange Figurine), for a Tri-edge alpha. Only the first match of the list is offered.
if be:SYSctlFlagFolder("IS", 11) == 1 then
    mswk61397 = "TALKFONT02/font00/I<109>"
    funcOneMessage(mswk61397)
    mswk61398 = "TALKFONT02/font00/I<110>"
    funcOneMessage(mswk61398)
    -- For the trade script: g_SItem... is what he takes, g_TItem... what he gives. DB is the table, ID the row in it.
    g_SItemDB = "impItem"
    g_SItemID = 11
    g_TItemDB = "weapon"
    g_TItemID = 135
-- Crusher alpha for Grand Blade beta. The 0 after IS is the first player: only his folder is searched.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 10, 0, 0) == 1 then
    mswk61399 = "TALKFONT02/font00/I<111>"
    funcOneMessage(mswk61399)
    mswk61400 = "TALKFONT02/font00/I<112>"
    funcOneMessage(mswk61400)
    g_SItemDB = "weapon"
    g_SItemID = 10
    g_TItemDB = "weapon"
    g_TItemID = 226
-- Victor Sword alpha for Mighty Talon gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 35, 0, 0) == 1 then
    mswk61401 = "TALKFONT02/font00/I<113>"
    funcOneMessage(mswk61401)
    mswk61402 = "TALKFONT02/font00/I<114>"
    funcOneMessage(mswk61402)
    g_SItemDB = "weapon"
    g_SItemID = 35
    g_TItemDB = "weapon"
    g_TItemID = 177
-- Denji Prince alpha for Dbl Axe gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 85, 0, 0) == 1 then
    mswk61403 = "TALKFONT02/font00/I<115>"
    funcOneMessage(mswk61403)
    mswk61404 = "TALKFONT02/font00/I<116>"
    funcOneMessage(mswk61404)
    g_SItemDB = "weapon"
    g_SItemID = 85
    g_TItemDB = "weapon"
    g_TItemID = 102
-- Armor Board alpha for Dragoon alpha. The table armor2 holds the Boards.
elseif be:SYSctlDeviceFolder("IS", 0, "armor2", 21, 0, 0) == 1 then
    mswk61405 = "TALKFONT02/font00/I<117>"
    funcOneMessage(mswk61405)
    mswk61406 = "TALKFONT02/font00/I<118>"
    funcOneMessage(mswk61406)
    g_SItemDB = "armor2"
    g_SItemID = 21
    g_TItemDB = "weapon"
    g_TItemID = 70
-- Mighty Talon beta for Dark Board alpha.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 176, 0, 0) == 1 then
    mswk61407 = "TALKFONT02/font00/I<119>"
    funcOneMessage(mswk61407)
    mswk61408 = "TALKFONT02/font00/I<120>"
    funcOneMessage(mswk61408)
    g_SItemDB = "weapon"
    g_SItemID = 176
    g_TItemDB = "armor2"
    g_TItemID = 18
-- Dbl Rapier beta for Flame Rose beta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 151, 0, 0) == 1 then
    mswk61409 = "TALKFONT02/font00/I<121>"
    funcOneMessage(mswk61409)
    mswk61410 = "TALKFONT02/font00/I<122>"
    funcOneMessage(mswk61410)
    g_SItemDB = "weapon"
    g_SItemID = 151
    g_TItemDB = "weapon"
    g_TItemID = 166
-- Battle Hawk beta for Kamikiri Maru delta.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 1, 0, 0) == 1 then
    mswk61411 = "TALKFONT02/font00/I<123>"
    funcOneMessage(mswk61411)
    mswk61412 = "TALKFONT02/font00/I<124>"
    funcOneMessage(mswk61412)
    g_SItemDB = "weapon"
    g_SItemID = 1
    g_TItemDB = "weapon"
    g_TItemID = 78
-- Onslaught alpha for Doom Bringer alpha (called Death Bringer in the talk).
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 45, 0, 0) == 1 then
    mswk61413 = "TALKFONT02/font00/I<125>"
    funcOneMessage(mswk61413)
    mswk61414 = "TALKFONT02/font00/I<126>"
    funcOneMessage(mswk61414)
    g_SItemDB = "weapon"
    g_SItemID = 45
    g_TItemDB = "weapon"
    g_TItemID = 145
-- Nothing he wants: two pages, and the talk is over.
else
    mswk61415 = "TALKFONT02/font00/I<127>"
    funcOneMessage(mswk61415)
    mswk61416 = "TALKFONT02/font00/I<128>"
    funcOneMessage(mswk61416)
    funcCloseMessage("talk", "n_agumon", "アグモン")
end
-- Something was found (still 0 otherwise): let the player accept or refuse.
if g_SItemDB ~= 0 then
    mswk61417 = "TALKFONT02/font01/I<71>"
    mswk61418 = "TALKFONT02/font02/I<72>"
    mswk61419 = "TALKFONT02/font00/I<129>"
    mswk61420 = "TALKFONT02/font00/I<130>"
    funcChoiceMessage(mswk61417, mswk61418)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: he is glad, then the trade script swaps the items and closes the window.
    be:DMcase(0)
    funcOneMessage(mswk61419)
    be:DMsetLua("itemchange97.lua")
    -- Refused: he is annoyed, and nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61420)
    funcCloseMessage("talk", "n_agumon", "アグモン")
    be:DMswtEnd()
end
be:DMrun()
