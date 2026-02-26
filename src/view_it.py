import json
import sys


def print_header(title):
    print("\n" + "=" * 50)
    print(title)
    print("=" * 50)


def main():
    if len(sys.argv) < 2:
        print("Usage: python gltf_structure.py model.gltf")
        return

    filename = sys.argv[1]
    # filename = "table2.gltf"

    with open(filename, "r") as f:
        gltf = json.load(f)

    print_header("GLTF STRUCTURE")

    # ---- Scenes ----
    if "scenes" in gltf:
        print_header("Scenes")
        for i, scene in enumerate(gltf["scenes"]):
            print(f"Scene {i}")
            if "nodes" in scene:
                print("  Nodes:", scene["nodes"])

    # ---- Nodes ----
    if "nodes" in gltf:
        print_header("Nodes")
        for i, node in enumerate(gltf["nodes"]):
            print(f"Node {i}")
            if "name" in node:
                print("  Name:", node["name"])
            if "mesh" in node:
                print("  Mesh:", node["mesh"])
            if "children" in node:
                print("  Children:", node["children"])

    # ---- Meshes ----
    if "meshes" in gltf:
        print_header("Meshes")

        for i, mesh in enumerate(gltf["meshes"]):
            print(f"Mesh {i}")

            primitives = mesh.get("primitives", [])
            for j, prim in enumerate(primitives):
                print(f"  Primitive {j}")

                attributes = prim.get("attributes", {})
                for attr_name, accessor in attributes.items():
                    print(f"    {attr_name} -> accessor {accessor}")

                if "indices" in prim:
                    print(f"    indices -> accessor {prim['indices']}")

    # ---- Accessors ----
    if "accessors" in gltf:
        print_header("Accessors")

        for i, acc in enumerate(gltf["accessors"]):
            print(f"Accessor {i}")
            print("  bufferView:", acc.get("bufferView"))
            print("  count:", acc.get("count"))
            print("  type:", acc.get("type"))
            print("  componentType:", acc.get("componentType"))

    # ---- BufferViews ----
    if "bufferViews" in gltf:
        print_header("BufferViews")

        for i, bv in enumerate(gltf["bufferViews"]):
            print(f"BufferView {i}")
            print("  buffer:", bv.get("buffer"))
            print("  byteOffset:", bv.get("byteOffset", 0))
            print("  byteLength:", bv.get("byteLength"))

    # ---- Buffers ----
    if "buffers" in gltf:
        print_header("Buffers")

        for i, buf in enumerate(gltf["buffers"]):
            print(f"Buffer {i}")
            print("  uri:", buf.get("uri"))
            print("  byteLength:", buf.get("byteLength"))


if __name__ == "__main__":
    main()
