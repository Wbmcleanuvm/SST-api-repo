import subprocess
from chat import promptChat
from text_to_speech import textToSpeech

'''
dependencies:
pip: vosk, openai, elevenlabs,python-dotenv
bash: winget install ffpmeg
'''

def main():


    # #Runs audio Transcriber
    filename = "output/recording.wav"
    output = "Output.txt"
    # subprocess.run(f'vosk-transcriber -i {filename} -o {output}', shell = True)

    #read file input from text file and prompt chatgpt

    with open(output, "r") as file:
        content = file.read()

    # response = promptChat(content)
    # print(response)

    textToSpeech(content)
    




if __name__ == '__main__':
    main()