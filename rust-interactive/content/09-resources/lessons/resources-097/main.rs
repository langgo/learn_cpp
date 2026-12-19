use std::cell::Cell;

struct Note(&'static str);

impl Drop for Note {
    fn drop(&mut self) {
        println!("drop {}", self.0);
    }
}

fn main() {
    let slot = Cell::new(Note("draft"));
    slot.set(Note("final"));
    let kept = slot.into_inner();
    println!("kept {}", kept.0);
}
