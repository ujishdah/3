set -e
HERE="$(cd "$(dirname "$(readlink -f "$0")")" && pwd)"
cd "$HERE"
if [ "${SKIP_BUILD:-0}" != "1" ]; then
  source /opt/ros/humble/setup.bash
  colcon build --packages-up-to my_car caipan zhuanfa rm_nav_bringup \
    pb_omni_pid_pursuit_controller --symlink-install
fi
if [ "$#" -gt 0 ]; then EXTRA=$(printf ' %q' "$@"); else EXTRA=""; fi
cmd="ros2 launch my_car sim_decision.launch.py $EXTRA"
echo "Current CMD: $cmd"
gnome-terminal -- bash -c "source \"$HERE/sim_env.sh\";cd \"$HERE\";source /opt/ros/humble/setup.bash;source install/setup.bash;$cmd;exec bash;"
