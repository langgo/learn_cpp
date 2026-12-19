struct Gauge {
    value: i32,
}

impl Gauge {
    fn read(&self) -> i32 {
        self.value
    }
}

fn inspect(gauge: &Gauge) -> i32 {
    gauge.value
}

fn main() {
    let gauge = Gauge { value: 7 };
    println!("{}", gauge.read());
    println!("{}", inspect(&gauge));
}
