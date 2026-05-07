flowchart TD
  appStart[AppStart] --> loadConfig[LoadConfig config.ini]
  loadConfig --> createOverlay[CreateOverlayWindow topmost layered]
  createOverlay --> registerHotkeys[RegisterHotKey global]
  registerHotkeys --> initState[InitMode manual_or_auto]
  initState --> applyInitialMask[ApplyOverlayMask with crop]
  applyInitialMask --> eventLoop[MessageLoop]

  eventLoop -->|WM_HOTKEY ToggleOverlay| toggleOverlay[Show_or_Hide overlay]
  eventLoop -->|WM_HOTKEY SwitchMode| switchMode[Manual_or_Auto]
  eventLoop -->|WM_HOTKEY AdjustCrop| adjustCrop[Move_or_Resize manual crop]
  eventLoop -->|WM_TIMER 50ms| autoTrack[Try track active window]

  switchMode --> updateCrop[UpdateCropForMode]
  adjustCrop --> updateCrop
  autoTrack --> updateCrop

  updateCrop -->|manual| clampManual[ClampCropToScreen]
  updateCrop -->|auto| findWindow[FindTrackWindow ignore overlay]

  findWindow --> validWindow{Window valid and normal}
  validWindow -->|yes| readRect[GetWindowRect]
  validWindow -->|no| keepPrevious[Keep previous crop]

  readRect --> clampAuto[ClampCropToScreen]
  clampManual --> applyMask[ApplyOverlayMask]
  clampAuto --> applyMask
  keepPrevious --> applyMask

  toggleOverlay --> eventLoop
  applyMask --> eventLoop
