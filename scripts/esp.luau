local Players = game:GetService("Players")
local LocalPlayer = Players.LocalPlayer

local Camera = workspace.CurrentCamera

-- from google ai sorry
local function worldToViewportPoint(camera, worldPoint)
  local viewportSize = getwindowsize()
  local cameraCFrame = camera.CFrame

  local relativePos = cameraCFrame:PointToObjectSpace(worldPoint)
  local depth = -relativePos.Z

  local verticalFovRad = math.rad(camera.FieldOfView)
  local tanHalfFovY = math.tan(verticalFovRad / 2)
  local aspectRatio = viewportSize.X / viewportSize.Y
  local tanHalfFovX = tanHalfFovY * aspectRatio

  if depth == 0 then
    return Vector3.new(viewportSize.X / 2, viewportSize.Y / 2, 0), false
  end

  local absDepth = math.abs(depth)
  local ndcX = relativePos.X / (absDepth * tanHalfFovX)
  local ndcY = relativePos.Y / (absDepth * tanHalfFovY)

  local screenX = (ndcX + 1) * 0.5 * viewportSize.X
  local screenY = (1 - ndcY) * 0.5 * viewportSize.Y

  local onScreen = depth > 0 
    and screenX >= 0 and screenX <= viewportSize.X 
    and screenY >= 0 and screenY <= viewportSize.Y

  return Vector3.new(screenX, screenY, depth), onScreen
end

newrenderconnection(function()
  xpcall(function()
    for _, player in Players:GetPlayers() do
      if player == LocalPlayer then
        continue
      end
      local char = player.Character
      if not char then
        continue
      end
      local head = char:FindFirstChild("Head")
      if not head then
        continue
      end

      local pos, onscreen = worldToViewportPoint(Camera, head.Position)
      if not onscreen then
        continue
      end

      local viewportSize = getwindowsize()
      drawline(viewportSize.X / 2, viewportSize.Y, pos.X, pos.Y, 3)
    end
  end, print)
end)
