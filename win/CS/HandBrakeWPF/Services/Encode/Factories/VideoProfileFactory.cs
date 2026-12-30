// --------------------------------------------------------------------------------------------------------------------
// <copyright file="VideoProfileFactory.cs" company="HandBrake Project (http://handbrake.fr)">
//   This file is part of the HandBrake source code - It may be used under the terms of the GNU General Public License.
// </copyright>
// <summary>
//   The video profile factory.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

namespace HandBrakeWPF.Services.Encode.Factories
{
    /// <summary>
    /// The video profile factory.
    /// </summary>
    public class VideoProfileFactory
    {
        /// <summary>
        /// The get display name for a given short name.
        /// LibHB doesn't currently support this.
        /// </summary>
        /// <param name="shortName">
        /// The short name.
        /// </param>
        /// <returns>
        /// The <see cref="string"/>.
        /// </returns>
        public static string GetDisplayName(string shortName)
        {
            switch (shortName)
            {
                case "auto":
                    return "Auto";
                case "main":
                    return "Main";
                case "high":
                    return "High";
                case "baseline":
                    return "Baseline";
                case "main10":
                    return "Main 10bit";
                case "mainstillpicture":
                    return "Main Still Picture";
                case "ss":
                    return "SS";
                case "snr":
                    return "SNR";
                case "simple":
                    return "Simple";
                case "lb":
                    return "LB";
                case "sq":
                    return "SQ";
                case "hq":
                    return "HQ";
                case "hqx":
                    return "HQX";
                case "proxy":
                    return "Proxy";
                case "lt":
                    return "LT";
                case "standard":
                    return "Standard";
                case "4444xq":
                    return "4444XQ";
                case "high10":
                    return "High 10bit";
                case "high422":
                    return "High 4:2:2";
                case "high444":
                    return "High 4:4:4";
                 case "main444-intra":
                    return "Main 4:4:4 Intra";
                case "main444-8":
                    return "Main 4:4:4 8bit";					
                case "main10-intra":
                    return "Main 10bit Intra";
                case "main422-10":
                    return "Main 4:2:2 10bit";
                case "main422-10-intra":
                    return "Main 4:2:2 10bit Intra";
                case "main444-10":
                    return "Main 4:4:4 10bit";
                case "main444-10-intra":
                    return "Main 4:4:4 10bit Intra";
                case "main12":
                    return "Main 12bit";
                case "main12-intra":
                    return "Main 12bit Intra";
                case "main422-12":
                    return "Main 4:2:2 12bit";
                case "main422-12-intra":
                    return "Main 4:2:2 12bit Intra";
                case "main444-12":
                    return "Main 4:4:4 12bit";
                case "main444-12-intra":
                    return "Main 4:4:4 12bit Intra";
            }

            return shortName;
        }
    }
}
