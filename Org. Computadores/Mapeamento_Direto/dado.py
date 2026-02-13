class Dado:
    def __init__(self, tag):
        self.tag = tag
        self.valor = None
        self.valido = None
        self.sujo = None

    def __eq__(self, value):
        print("value ", value)
        return self.tag == value