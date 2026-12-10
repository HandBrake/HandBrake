// --------------------------------------------------------------------------------------------------------------------
// <copyright file="VideoTuneFactory.cs" company="HandBrake Project (http://handbrake.fr)">
//   This file is part of the HandBrake source code - It may be used under the terms of the GNU General Public License.
// </copyright>
// <summary>
//   The video tune factory.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

namespace HandBrakeWPF.Services.Encode.Factories
{
    /// <summary>
    /// The video tune factory.
    /// </summary>
    public class VideoTuneFactory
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
                case "film":
                    return "Film";
                case "animation":
                    return "Animation";
                case "grain":
                    return "Grain";
                case "stillimage":
                    return "Still Image";
                case "vq":
                    return "Visual Quality";
                case "psnr":
                    return "Peak Signal-to-Noise Ratio";
                case "ssim":
                    return "Structural Similarity Index";
                case "iq":
                    return "Image Quality";
                case "screen":
                    return "Screen";
                case "fastdecode":
                    return "Fast Decode";
                case "zerolatency":
                    return "Zero Latency";
                case "hq":
                    return "High Quality";
                case "uhq":
                    return "Ultra High Quality";
                case "ll":
                    return "Low Latency";
                case "ull":
                    return "Ultra Low Latency";
                case "lossless":
                    return "Lossless";
                case "ms-ssim":
                    return "Multi-Scale Structural Similarity Index";
                case "vmaf":
                    return "Video Multi-Method Assessment Fusion";
            }

            return shortName;
        }
    }
}
