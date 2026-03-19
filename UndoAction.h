#pragma once

class UndoAction {
public:
    virtual void undo() = 0;
    virtual void redo() = 0;
    virtual ~UndoAction() = default;
};