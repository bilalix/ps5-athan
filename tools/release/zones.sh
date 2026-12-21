# Source from the project root for the versioned release build.
mkdir -p build
zone_root=$(mktemp -d "$PWD/build/zone-data-XXXXXX")
zic -b fat -d "$zone_root/all" tools/release/tzdata.zi
mkdir "$zone_root/selected"
while read -r name; do
    [[ "$name" =~ ^[a-zA-Z0-9_+/-]+$ ]]
    mkdir -p "$zone_root/selected/$(dirname "$name")"
    cp "$zone_root/all/$name" "$zone_root/selected/$name"
done <tools/release/zones.txt
export PYTHONTZPATH="$zone_root/selected"
