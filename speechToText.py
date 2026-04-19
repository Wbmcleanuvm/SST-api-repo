import subprocess
import os

def main():
    filename = "recording.wav"
    output = "Output.txt"
    subprocess.run(f'vosk-transcriber -i {filename} -o {output}', shell = True)


if __name__ == '__main__':
    main()