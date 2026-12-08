#!/usr/bin/env python3
"""
Competitive Programming Snippet Generator
Dynamically loads snippets from snippets/*.cpp files and generates VS Code snippets.

Usage:
    python3 snippet.py          # Generate snippets
    python3 snippet.py --list   # List available snippets
"""

import json
import os
import sys
from pathlib import Path

# Configuration
SNIPPETS_DIR = Path(__file__).parent / "snippets"
CONFIG_FILE = SNIPPETS_DIR / "snippets_config.json"
VSCODE_SNIPPETS_DIR = Path.home() / "Library/Application Support/Code/User/snippets"
OUTPUT_FILE = VSCODE_SNIPPETS_DIR / "cpp.json"

def load_config():
    """Load snippet configuration from JSON file."""
    try:
        with open(CONFIG_FILE, 'r') as f:
            return json.load(f)
    except FileNotFoundError:
        print(f"❌ Error: Configuration file not found: {CONFIG_FILE}")
        sys.exit(1)
    except json.JSONDecodeError as e:
        print(f"❌ Error: Invalid JSON in configuration file: {e}")
        sys.exit(1)

def load_snippet_body(filepath):
    """Load snippet body from .cpp file."""
    try:
        with open(filepath, 'r') as f:
            content = f.read()
            return content.rstrip('\n')
    except FileNotFoundError:
        print(f"❌ Error: Snippet file not found: {filepath}")
        return None

def create_vscode_snippet(name, prefix, body, description):
    """Create VS Code snippet format."""
    lines = body.split('\n')
    return {
        "prefix": prefix,
        "body": lines,
        "description": description
    }

def generate_snippets():
    """Generate VS Code snippets from configuration."""
    config = load_config()
    snippets = {}
    
    print("🚀 Competitive Programming Snippet Generator")
    print("=" * 60)
    print()
    
    for snippet_config in config['snippets']:
        name = snippet_config['name']
        prefix = snippet_config['prefix']
        file_path = Path(snippet_config['file'])
        description = snippet_config['description']
        
        # Resolve file path relative to script directory
        full_path = Path(__file__).parent / file_path
        
        # Load snippet body
        body = load_snippet_body(full_path)
        if body is None:
            continue
        
        # Create VS Code snippet
        snippets[name] = create_vscode_snippet(name, prefix, body, description)
        
        # Print status
        line_count = len(body.split('\n'))
        print(f"✅ {name:30} → {prefix:20} ({line_count} lines)")
    
    # Ensure VS Code snippets directory exists
    VSCODE_SNIPPETS_DIR.mkdir(parents=True, exist_ok=True)
    
    # Write snippets to file
    with open(OUTPUT_FILE, 'w') as f:
        json.dump(snippets, f, indent=2)
    
    print()
    print(f"✅ Generated {len(snippets)} snippets")
    print(f"📁 Saved to: {OUTPUT_FILE}")
    print()
    print("💡 Usage: Type the prefix in a .cpp file and press Tab")
    print()

def list_snippets():
    """List all available snippets."""
    config = load_config()
    
    print("📋 Available Snippets")
    print("=" * 60)
    print(f"{'Prefix':<20} {'Description':<40}")
    print("-" * 60)
    
    for snippet_config in config['snippets']:
        prefix = snippet_config['prefix']
        description = snippet_config['description']
        print(f"{prefix:<20} {description:<40}")
    
    print()
    print(f"Total: {len(config['snippets'])} snippets")

def main():
    """Main entry point."""
    if len(sys.argv) > 1:
        if sys.argv[1] == '--list':
            list_snippets()
        elif sys.argv[1] in ['-h', '--help']:
            print(__doc__)
        else:
            print(f"Unknown option: {sys.argv[1]}")
            print(__doc__)
            sys.exit(1)
    else:
        generate_snippets()

if __name__ == '__main__':
    main()