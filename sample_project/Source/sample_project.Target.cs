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
using System.Collections.Generic;

public class sample_projectTarget : TargetRules
{
	public sample_projectTarget( TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		if (!(Platform == UnrealTargetPlatform.Win64 && Version.MajorVersion == 5 && Version.MinorVersion == 6) &&
			!DisablePlugins.Contains("BinkMedia"))
		{
			// Installed-engine game targets cannot toggle plugins in their shared build environment.
			BuildPlugins.Add("BinkMedia");
			bRuntimeDependenciesComeFromBuildPlugins = true;
		}
		ExtraModuleNames.AddRange( new string[] { "sample_project" } );
		
		bLegacyParentIncludePaths = false;
		CppStandard = CppStandardVersion.Default;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
	}
}
