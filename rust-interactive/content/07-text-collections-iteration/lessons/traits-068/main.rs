use std::ops::{Index, IndexMut};

struct Slots([u8; 2]);

impl Index<usize> for Slots {
    type Output = u8;

    fn index(&self, slot: usize) -> &Self::Output {
        &self.0[slot]
    }
}

impl IndexMut<usize> for Slots {
    fn index_mut(&mut self, slot: usize) -> &mut Self::Output {
        &mut self.0[slot]
    }
}

fn clear_first<T: IndexMut<usize, Output = u8>>(slots: &mut T) {
    slots[0] = 0;
}

fn main() {
    let mut wrapped = Slots([2, 3]);
    let mut plain = [7, 8];
    clear_first(&mut wrapped);
    clear_first(&mut plain);
    println!("wrapped={} {}", wrapped[0], wrapped[1]);
    println!("plain={} {}", plain[0], plain[1]);
}
