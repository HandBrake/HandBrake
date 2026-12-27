// --------------------------------------------------------------------------------------------------------------------
// <copyright file="WorkerStatusResult.cs" company="HandBrake Project (http://handbrake.fr)">
//   This file is part of the HandBrake source code - It may be used under the terms of the GNU General Public License.
// </copyright>
// <summary>
//   Defines the WorkerStatusResult type.
// </summary>
// --------------------------------------------------------------------------------------------------------------------

namespace HandBrake.Worker.Routing.Results
{
    public class WorkerStatusResult
    {
        public string Status { get; set; }

        public double? Progress { get; set; }
    }
}
