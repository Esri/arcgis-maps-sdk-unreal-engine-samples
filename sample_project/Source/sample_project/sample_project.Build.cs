/* Copyright 2022 Esri
 *
 * Licensed under the Apache License Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

using UnrealBuildTool;
using System.Linq;

public class sample_project : ModuleRules
{
	public sample_project(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "UMG",
			"HTTP", "Json","JsonUtilities", "EnhancedInput", "ArcGISMapsSDK", "ArcGISSamples", "WebSockets"
		});

		PrivateDependencyModuleNames.Add("MediaAssets");

		bool bUseBink = !(Target.Platform == UnrealTargetPlatform.Win64 &&
			Target.Version.MajorVersion == 5 && Target.Version.MinorVersion == 6) &&
			!Target.DisablePlugins.Contains("BinkMedia");
		PrivateDefinitions.Add("WITH_SAMPLE_BINK=" + (bUseBink ? "1" : "0"));
		if (bUseBink)
		{
			PrivateDependencyModuleNames.Add("BinkMediaPlayer");
			PrivateDependencyModuleNames.Add("Projects");
		}

		// Uncomment if you are using Slate UI
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
