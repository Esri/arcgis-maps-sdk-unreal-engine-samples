# Compare Gaussian splats with other 3D layers

This desktop C++ sample uses the Gaussian splat layer and budget APIs in ArcGIS Maps SDK for Unreal Engine 2.5. It uses the same locations and viewpoints as the [Unity sample](https://github.com/Esri/arcgis-maps-sdk-unity-samples/tree/main/sample_project/Assets/SampleViewer/Samples/GaussianSplatLayer).

![Downtown Boston with 3D Tiles on the left and Gaussian splats on the right](GaussianSplatLayer.png)

## How to use the sample

1. Play **SampleViewerLevel**, enter an ArcGIS API key, and choose **Samples > C++ > Gaussian Splat Layer**. Alternatively, open **GaussianSplatLayer** directly, set the key in the ArcGIS Maps SDK project settings or on **ArcGISMapActor**, and click **Play**.
2. Drag the round purple handle on the white divider across Downtown Boston. The left side shows 3D Tiles and the right side shows Gaussian splats. Navigate with the ArcGIS pawn to inspect both layers from the same viewpoint.
3. Select the gear icon to open **Visualize Gaussian Splat**. Choose a location from **Scene** to restore the comparison, divider position, and labels. The up arrow collapses the panel.
4. Drag **Splat Budget Factor** to preview a value from 0.1 to 2.0. Release to apply it, or use the arrow keys to apply one step at a time. The default is 1.0. Turn off **Enable Comparison Slider** to view only the splats.
5. Use the **Info** icon to reopen the **Instructions** banner. When playing the level directly, select the logo in the upper left to return to the Sample Viewer.

## How it works

`AGaussianSplatComparison` sets the local map origin, places the pawn at a WGS84 viewpoint, and shows the selected pair of layers over World Imagery and Terrain3D. It keeps all five pairs on the map and switches their visibility instead of replacing layers when the scene changes.

The left layer's streamed meshes and point billboards are visible only in a scene capture. The capture uses the main camera without the desktop splat post-process pass.

The **GaussianSplatLayer** Level Blueprint creates the `UserInterface/UI_GaussianSplatLayer` UMG Widget Blueprint and removes it when the level closes. Open the widget in **Designer** to edit the layout, shared Sample Viewer icons, Chakra Petch fonts, and Instructions animation. Open **Graph** to edit the controls and divider behavior.

The widget clips the full-size capture at the divider without changing its projection. Disabling comparison turns off the capture and hides the left layer. Leaving the level restores the previous SDK-wide splat budget.

## About the data

Capture dates and coverage may differ. See the ArcGIS Online items for credits and terms of use.

| Scene | Left layer | Right layer |
|---|---|---|
| Downtown Boston | [3D Tiles](https://www.arcgis.com/home/item.html?id=1e4d88a748ee4fe989f8e45e52fdf75d) | [Gaussian splats](https://www.arcgis.com/home/item.html?id=9c3cef8c4d9545be83574365d4f929d8) |
| Building Construction Site, Redlands | [Point cloud](https://www.arcgis.com/home/item.html?id=fd915418c2544e77a42826ee3b492f8a) | [Gaussian splats](https://www.arcgis.com/home/item.html?id=5cd49045be9a4a28a46ea74ce268a4d2) |
| Stuttgart | [Integrated mesh](https://www.arcgis.com/home/item.html?id=d2df22cca94144488b0fe0e21d26ada9) | [Gaussian splats](https://www.arcgis.com/home/item.html?id=9220ac489a604e7eba02ffe4f6d40f84) |
| Denver Stadium | [Point cloud](https://www.arcgis.com/home/item.html?id=ea9bbc1b7de7459493b6bd21060fe47d) | [Gaussian splats](https://www.arcgis.com/home/item.html?id=a1edea97b7be4324b32bff4619595978) |
| Industrial Facility, Vietnam | [Integrated mesh](https://www.arcgis.com/home/item.html?id=7ed4b26defdc4143b2a0629751224e9d) | [Gaussian splats](https://www.arcgis.com/home/item.html?id=d271ecae011d4fc29bb5dab1b55884a9) |
