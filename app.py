
from flask import Flask, render_template, request, jsonify
import subprocess
import json
import os

app = Flask(__name__)

PROJECT_DIR = os.path.dirname(os.path.abspath(__file__))
BACKEND = os.path.join(PROJECT_DIR, "gui_backend")


def run_backend(*args):
    try:
        result = subprocess.run(
            [BACKEND, *map(str, args)],
            cwd=PROJECT_DIR,
            capture_output=True,
            text=True,
            timeout=30
        )

        if result.returncode != 0:
            return {"error": result.stderr or "Backend command failed"}

        return json.loads(result.stdout)

    except subprocess.TimeoutExpired:
        return {"error": "Operation timed out"}
    except json.JSONDecodeError:
        return {"error": "Invalid response from C++ backend"}
    except Exception as error:
        return {"error": str(error)}


@app.route("/")
def home():
    return render_template("index.html")


@app.route("/api/scan", methods=["POST"])
def scan():
    directory = request.json.get("directory", "").strip()
    if not directory:
        return jsonify({"error": "Please enter a directory"})
    return jsonify(run_backend("scan", directory))


@app.route("/api/duplicates", methods=["POST"])
def duplicates():
    directory = request.json.get("directory", "").strip()
    if not directory:
        return jsonify({"error": "Please enter a directory"})
    return jsonify(run_backend("duplicates", directory))


@app.route("/api/categories", methods=["POST"])
def categories():
    directory = request.json.get("directory", "").strip()
    if not directory:
        return jsonify({"error": "Please enter a directory"})
    return jsonify(run_backend("categories", directory))


@app.route("/api/storage")
def storage():
    return jsonify(run_backend("storage"))


@app.route("/api/records")
def records():
    return jsonify(run_backend("records"))


@app.route("/api/add", methods=["POST"])
def add():
    data = request.json
    name = data.get("name", "").strip()
    size = data.get("size", "")

    if not name or not str(size).isdigit():
        return jsonify({"error": "Enter a valid name and size"})

    return jsonify(run_backend("add", name, size))


@app.route("/api/search", methods=["POST"])
def search():
    name = request.json.get("name", "").strip()
    if not name:
        return jsonify({"error": "Enter a file name"})
    return jsonify(run_backend("search", name))


@app.route("/api/delete", methods=["POST"])
def delete():
    name = request.json.get("name", "").strip()
    if not name:
        return jsonify({"error": "Enter a file name"})
    return jsonify(run_backend("delete", name))


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=8080, debug=False)
