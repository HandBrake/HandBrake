// --------------------------------------------------------------------------------------------------------------------
// <copyright file="AudioPlayer.cs" company="HandBrake Project (http://handbrake.fr)">
//   This file is part of the HandBrake source code - It may be used under the terms of the GNU General Public License.
// </copyright>
// --------------------------------------------------------------------------------------------------------------------

namespace HandBrakeWPF.Utilities
{
    using System;
    using System.Collections.Generic;
    using System.IO;
    using System.Windows;
    using System.Windows.Media;

    public static class AudioPlayer
    {
        private static readonly HashSet<MediaPlayer> ActivePlayers = new HashSet<MediaPlayer>();

        public static void Play(string filePath, Action<Exception> onError)
        {
            Application.Current.Dispatcher.BeginInvoke(new Action(() =>
            {
                MediaPlayer player = null;

                void ClosePlayer()
                {
                    player.Close();
                    ActivePlayers.Remove(player);
                }

                try
                {
                    player = new MediaPlayer();
                    ActivePlayers.Add(player);
                    player.MediaEnded += (sender, args) => ClosePlayer();
                    player.MediaFailed += (sender, args) =>
                    {
                        ClosePlayer();
                        onError(args.ErrorException);
                    };
                    player.Open(new Uri(Path.GetFullPath(filePath)));
                    player.Play();
                }
                catch (Exception ex)
                {
                    if (player != null)
                    {
                        ClosePlayer();
                    }

                    onError(ex);
                }
            }));
        }
    }
}
