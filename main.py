import subprocess
import os
from chat import promptChat

def main():
    #Runs audio Transcriber
    filename = "output/recording.wav"
    output = "Output.txt"
    subprocess.run(f'vosk-transcriber -i {filename} -o {output}', shell = True)

    #read file input from text file and prompt chatgpt

    #with open(output, "r") as file:
     #   content = file.read()

    #response = promptChat(content)

    




if __name__ == '__main__':
    main()