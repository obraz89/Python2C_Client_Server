# mymodel.py
import os
import datetime

class MyModel:
    def __init__(self, name="Default Model"):
        self.name = name

    def predict(self, data):
        current_time = datetime.datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        result = f"Model '{self.name}' processed data: {data} at {current_time}"
        return result

    def load_data(self, filename):
        try:
            with open(filename, 'r') as f:
                data = f.read()
                return data
        except FileNotFoundError:
            return None
