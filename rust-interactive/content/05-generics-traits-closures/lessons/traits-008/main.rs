struct Meter<T> {
    value: T,
}
impl Meter<u32> {
    fn doubled(&self) -> u32 {
        self.value * 2
    }
}
fn main() {
    let meter = Meter { value: 7_u32 };
    println!("{}", meter.doubled());
}
