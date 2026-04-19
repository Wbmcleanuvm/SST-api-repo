from openai import OpenAI
'''
I don't want to pay for a token right now so i will be using this dummy token
'''
def promptChat(prompt):
    client = OpenAI(api_key= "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")

    response = client.responses.create(
        model="gpt-5.4",
        input= prompt
    )
    return(response.output_text)
