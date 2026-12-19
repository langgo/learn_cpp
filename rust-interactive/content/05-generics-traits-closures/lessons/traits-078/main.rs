trait Measure { fn value(&self) -> u32; }
struct Reading(u32);
impl Measure for Reading { fn value(&self) -> u32 { self.0 } }
impl Reading { fn doubled(&self) -> u32 { self.0 * 2 } }
fn main() {
    let reading = Reading(4);
    println!("value={} doubled={}", reading.value(), reading.doubled());
}
