-- hostLoad.lua
-- Sets the highest difficulty offered in the list: the third when flag 77 is on, otherwise the second when flag 711
-- is on, otherwise only the first.
if be:FLGisOn(77) == 1 then
    be:LISsetDifficultMax(2)
elseif be:FLGisOn(711) == 1 then
    be:LISsetDifficultMax(1)
else
    be:LISsetDifficultMax(0)
end
