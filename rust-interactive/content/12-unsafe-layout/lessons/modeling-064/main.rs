struct Header { tag: u8, length: u32 }
fn encode(header: &Header) -> [u8; 5] {
    let length = header.length.to_le_bytes();
    [header.tag, length[0], length[1], length[2], length[3]]
}
fn main() {
    let header = Header { tag: 2, length: 258 };
    let wire = encode(&header);
    assert_eq!(wire, [2, 2, 1, 0, 0]);
    println!("memory_size={} alignment={}", std::mem::size_of::<Header>(), std::mem::align_of::<Header>());
    println!("wire_len={} bytes={wire:?}", wire.len());
}
