from elevenlabs.client import ElevenLabs
from elevenlabs.play import play

def textToSpeech(prompt):
    with open("elevenlabs_key.txt", "r") as file:
        token = file.read().strip()

    client = ElevenLabs(
        api_key= token
    )

    audio = client.text_to_speech.convert(
        text= prompt,
        voice_id="JBFqnCBsd6RMkjVDRZzb",
        model_id="eleven_multilingual_v2",
        output_format="mp3_44100_128",
    )

    play(audio)