local M = {}
--[[ a long
comment ]]
local s = [==[ raw ]] text ]==]
function M.add(a, b, ...)
  local t = { a, b, n = select("#", ...), ["k"] = 1 }
  for i, v in ipairs(t) do t[i] = v * 2 end
  while #t > 10 do table.remove(t) end
  if a == b then return s .. "x" elseif a ~= nil then goto done else repeat a = 1 until a end
  ::done::
  return t, function() return not a and -b or 0x1F end
end
return M
