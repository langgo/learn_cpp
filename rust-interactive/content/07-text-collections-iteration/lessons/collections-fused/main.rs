struct Pulse {
    tick: usize,
}

impl Iterator for Pulse {
    type Item = i32;
    fn next(&mut self) -> Option<Self::Item> {
        self.tick += 1;
        match self.tick {
            1 => Some(10),
            3 => Some(30),
            _ => None,
        }
    }
}

fn main() {
    let mut raw = Pulse { tick: 0 };
    println!("raw={:?},{:?},{:?}", raw.next(), raw.next(), raw.next());
    let mut fused = Pulse { tick: 0 }.fuse();
    println!("fused={:?},{:?},{:?}", fused.next(), fused.next(), fused.next());
}
