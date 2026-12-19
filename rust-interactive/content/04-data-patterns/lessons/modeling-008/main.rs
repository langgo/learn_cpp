struct Meter {
    reading: i32,
}

impl Meter {
    fn read(&self) -> i32 {
        self.reading
    }
}

fn main() {
    let meter = Meter { reading: 6 };
    println!("{}", meter.read());
    println!("{}", meter.reading);
}
