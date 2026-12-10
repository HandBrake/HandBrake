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
                    return "Main 10";
                case "mainstillpicture":
                    return "Main Still Picture";
                case "ss":
                    return "Spatially Scalable";
                case "snr":
                    return "SNR Scalable";
                case "simple":
                    return "Simple";
                case "lb":
                    return "Low Bitrate";
                case "sq":
                    return "Standard Quality";
                case "hq":
                    return "High Quality";
                case "hqx":
                    return "High Quality Extended";
                case "proxy":
                    return "Proxy";
                case "lt":
                    return "Lite";
                case "standard":
                    return "Standard";
                case "4444xq":
                    return "4444 Extra Quality";
                case "high10":
                    return "High 10";
                case "high422":
                    return "High 422";
                case "high444":
                    return "High 444";
                 case "main444-intra":
                    return "Main 444-Intra";
                case "main444-8":
                    return "Main 444-8";					
                case "main10-intra":
                    return "Main 10-Intra";
                case "main422-10":
                    return "Main 422-10";
                case "main422-10-intra":
                    return "Main 422-10-Intra";
                case "main444-10":
                    return "Main 444-10";
                case "main444-10-intra":
                    return "Main 444-10-Intra";
                case "main12":
                    return "Main 12";
                case "main12-intra":
                    return "Main 12-Intra";
                case "main422-12":
                    return "Main 422-12";
                case "main422-12-intra":
                    return "Main 422-12-Intra";
                case "main444-12":
                    return "Main 444-12";
                case "main444-12-intra":
                    return "Main 444-12-Intra";
            }

            return shortName;
        }
    }
}
