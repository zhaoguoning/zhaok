#include "UndoManager.h"

UndoManager::UndoManager() {
}

UndoManager::~UndoManager() {
    clear();
}

void UndoManager::pushUndo(const UndoRecord& record) {
    _undoStack.push(record);
}

bool UndoManager::popUndo(UndoRecord& outRecord) {
    if (_undoStack.empty()) {
        return false;
    }
    outRecord = _undoStack.top();
    _undoStack.pop();
    return true;
}

bool UndoManager::canUndo() const {
    return !_undoStack.empty();
}

void UndoManager::clear() {
    while (!_undoStack.empty()) {
        _undoStack.pop();
    }
}
