trait Source {
    type Item;
    fn read(&self) -> Self::Item;
}

trait Sink {
    type Item;
    fn write(&mut self, value: Self::Item);
}

struct Pipe { value: u16 }

impl Source for Pipe {
    type Item = u16;
    fn read(&self) -> u16 { self.value + 1 }
}

impl Sink for Pipe {
    type Item = u16;
    fn write(&mut self, value: u16) { self.value = value; }
}

fn transfer<T>(pipe: &mut T)
where
    T: Source + Sink<Item = <T as Source>::Item>,
{
    let value: <T as Source>::Item = pipe.read();
    pipe.write(value);
}

fn main() {
    let mut pipe = Pipe { value: 7 };
    transfer(&mut pipe);
    println!("value={}", pipe.value);
}
